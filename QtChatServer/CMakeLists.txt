cmake_minimum_required(VERSION 3.12)

project(QtChatServer VERSION 0.1 LANGUAGES CXX)

# Настройка компилятора
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# Поиск Qt6
set(CHAT_LIBRARIES)
set(Qt6Modules Core Widgets Network Sql)
foreach(QtModule IN LISTS Qt6Modules)
    list(APPEND CHAT_LIBRARIES Qt6::${QtModule})
endforeach(QtModule)
find_package(Qt6 COMPONENTS ${Qt6Modules} REQUIRED LinguistTools)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)
find_package(Qt6 REQUIRED COMPONENTS Core)

# Поиск lupdate
find_program(LUPDATE_EXECUTABLE NAMES lupdate)
if(NOT LUPDATE_EXECUTABLE)
    message(FATAL_ERROR "lupdate not found!")
endif()

# Сбор файлов
file(GLOB_RECURSE SRC_FILES src/*.cpp)
file(GLOB_RECURSE HEADERS_FILES src/*.h)
file(GLOB_RECURSE RC_FILES src/*.qrc)
file(GLOB_RECURSE UI_FILES src/*.ui)

# Настройка автоматической обработки
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

qt6_wrap_ui(QUI ${UI_FILES})
qt6_add_resources(QRC ${RC_FILES})

# Настройка переводов
set(TS_FILES ${CMAKE_CURRENT_SOURCE_DIR}/translations/my_ru.ts)
file(GLOB_RECURSE TS_SOURCES RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} src/*.cpp src/*.h src/*.ui)
#file(GLOB_RECURSE TS_SOURCES "*.cpp" "*.h" "*.ui")
add_custom_target(translations)
foreach(_ts_file ${TS_FILES})
    get_filename_component(_ts_name ${_ts_file} NAME_WE)
    add_custom_command(
        OUTPUT "${_ts_file}"
        COMMAND ${LUPDATE_EXECUTABLE} -recursive
            ${CMAKE_CURRENT_SOURCE_DIR}
            -ts "${_ts_file}"
        DEPENDS ${TS_SOURCES}
    )
    add_custom_target(translate_${_ts_name} DEPENDS "${_ts_file}")
    add_dependencies(translations translate_${_ts_name})
endforeach()
qt6_add_lrelease(QM_FILES ${TS_FILES})

# Создание исполняемого файла
add_executable(${PROJECT_NAME} WIN32 ${SRC_FILES} ${HEADERS_FILES} ${RC_FILES} ${UI_FILES} ${QM_FILES})
target_link_libraries(${PROJECT_NAME} PRIVATE ${CHAT_LIBRARIES})

target_link_libraries(QtChatServer PRIVATE Qt6::Core)
target_link_libraries(QtChatServer PRIVATE Qt6::Core)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core)
