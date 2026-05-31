#include "entities/Person.h"

Person::Person()
    : Entity() {}

Person::Person(const CustomString& fn, const CustomString& ln)
    : Entity(), m_firstName(fn), m_lastName(ln) {}

CustomString Person::getFullName() const {
    return m_firstName + " " + m_lastName;
}

int Person::getAge() const {
    CustomDate today = CustomDate::today();
    int age = today.getYear() - m_dob.getYear();
    if (today.getMonth() < m_dob.getMonth() ||
        (today.getMonth() == m_dob.getMonth() && today.getDay() < m_dob.getDay())) {
        --age;
    }
    return age < 0 ? 0 : age;
}

bool Person::validateContact() const {
    return m_contactNumber.length() >= 7 && m_email.contains(CustomString("@"));
}

bool Person::operator<(const Person& other) const {
    return m_lastName < other.m_lastName;
}

CustomString Person::toString() const {
    return getFullName();
}

CustomString Person::getEntityType() const {
    return "Person";
}

static void writeCustomString(std::ofstream& out, const CustomString& value) {
    int len = value.length();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(value.c_str(), len);
}

static CustomString readCustomString(std::ifstream& in) {
    int len = 0;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    CustomString value(buffer);
    delete[] buffer;
    return value;
}

void Person::serialize(std::ofstream& out) const {
    out.write(reinterpret_cast<const char*>(&m_id), sizeof(m_id));
    writeCustomString(out, m_firstName);
    writeCustomString(out, m_lastName);
    writeCustomString(out, m_cnic);
    writeCustomString(out, m_contactNumber);
    writeCustomString(out, m_email);
    writeCustomString(out, m_address);
    int d = m_dob.getDay(), m = m_dob.getMonth(), y = m_dob.getYear();
    out.write(reinterpret_cast<const char*>(&d), sizeof(d));
    out.write(reinterpret_cast<const char*>(&m), sizeof(m));
    out.write(reinterpret_cast<const char*>(&y), sizeof(y));
}

void Person::deserialize(std::ifstream& in) {
    in.read(reinterpret_cast<char*>(&m_id), sizeof(m_id));
    m_firstName = readCustomString(in);
    m_lastName = readCustomString(in);
    m_cnic = readCustomString(in);
    m_contactNumber = readCustomString(in);
    m_email = readCustomString(in);
    m_address = readCustomString(in);
    int d, m, y;
    in.read(reinterpret_cast<char*>(&d), sizeof(d));
    in.read(reinterpret_cast<char*>(&m), sizeof(m));
    in.read(reinterpret_cast<char*>(&y), sizeof(y));
    m_dob = CustomDate(d, m, y);
}