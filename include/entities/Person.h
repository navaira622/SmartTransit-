#pragma once
#include "Entity.h"

class Person : public Entity {
protected:
    CustomString m_firstName;
    CustomString m_lastName;
    CustomString m_cnic;
    CustomString m_contactNumber;
    CustomString m_email;
    CustomString m_address;
    CustomDate m_dob;

public:
    Person();
    Person(const CustomString& fn, const CustomString& ln);

    CustomString getFullName() const;

    int getAge() const;
    bool validateContact() const;
    bool operator<(const Person& other) const;

    CustomString toString() const override;
    CustomString getEntityType() const override;

    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};