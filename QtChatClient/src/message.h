#ifndef MESSAGE_H
#define MESSAGE_H

#include <QString>

class Message
{
public:
    Message(const int& id, const QString& text, const int& from, const int& to, const int& status, const std::time_t& dateTime);
    ~Message() = default;
    const int& getId() const;
    const QString& getText() const;
    const int& getFrom() const;
    const int& getTo() const;
    const int& getStatus() const;
    const std::time_t& getTime() const;
private:
    int m_id;
    QString m_text;
    int m_from;
    int m_to;
    int m_status;
    std::time_t m_dateTime;
};

#endif // MESSAGE_H
