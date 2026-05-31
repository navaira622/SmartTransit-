#include "entities/Vehicle.h"
#include <stdexcept>           //enables runtime error

// Constructor
Vehicle::Vehicle()
    : Entity(),                 //Calls parent class constructor
    m_passengerCapacity(0),     //Constructor initializer list
    m_currentPassengers(0) {}

void Vehicle::configureBasicInfo(const CustomString& registrationNo,
                                 const CustomString& make,
                                 const CustomString& model,
                                 int passengerCapacity,
                                 const GeoCoordinate& position)
{
    m_registrationNo = registrationNo;   //Assigns values to object fields
    m_make = make;
    m_model = model;
    m_passengerCapacity = passengerCapacity;
    m_currentPosition = position;
}

// GETTERS

CustomString Vehicle::getRegistrationNo() const {    //This function belongs to the Vehicle class
    return m_registrationNo;
}

int Vehicle::getPassengerCapacity() const {
    return m_passengerCapacity;
}

int Vehicle::getCurrentPassengers() const {
    return m_currentPassengers;
}

GeoCoordinate Vehicle::getCurrentPosition() const {
    return m_currentPosition;
}

void Vehicle::updatePosition(const GeoCoordinate& pos) {
    m_currentPosition = pos;
}

//ENTITY INFO

CustomString Vehicle::toString() const {
    return CustomString("Vehicle: ") + m_registrationNo;  //Converts object to readable text
}

CustomString Vehicle::getEntityType() const {
    return CustomString("Vehicle");
}

//SERIALIZATION

void Vehicle::serialize(std::ofstream& out) const  //saving a Vehicle object into a file
{
    int len = 0;

    // ID
    out.write((char*)&m_id, sizeof(m_id));

    // registrationNo
    len = m_registrationNo.length();   //len  stores string length
    out.write((char*)&len, sizeof(len)); //store length
    out.write(m_registrationNo.c_str(), len); //write actual characters

    // make
    len = m_make.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_make.c_str(), len);

    // model
    len = m_model.length();
    out.write((char*)&len, sizeof(len));
    out.write(m_model.c_str(), len);

    // integers
    out.write((char*)&m_passengerCapacity, sizeof(m_passengerCapacity));
    out.write((char*)&m_currentPassengers, sizeof(m_currentPassengers));

    // GeoCoordinate
    double lat = m_currentPosition.getLatitude();
    double lon = m_currentPosition.getLongitude();

    out.write((char*)&lat, sizeof(lat));
    out.write((char*)&lon, sizeof(lon));
}

void Vehicle::deserialize(std::ifstream& in)
{
    auto readString = [&in](CustomString& target) {
        int len = 0;
        in.read((char*)&len, sizeof(len));
        if (!in.good() || len < 0 || len > 256) {
            throw std::runtime_error("Invalid vehicle data string length");
        }

        char* buffer = new char[len + 1];  //array that stores characters of a string
        in.read(buffer, len);
        if (!in.good()) {
            delete[] buffer;
            throw std::runtime_error("Invalid vehicle data content");
        }
        buffer[len] = '\0';
        target = CustomString(buffer);
        delete[] buffer;
    };

    std::streampos startPos = in.tellg();  //saving the current position in the file.

    // ID
    in.read((char*)&m_id, sizeof(m_id));

    int nextLen = 0;
    in.read((char*)&nextLen, sizeof(nextLen));  //reads the next string length from file
    if (!in.good()) {
        throw std::runtime_error("Invalid vehicle data header");
    }

    if (nextLen < 0 || nextLen > 256) {
        int duplicatedTypeLen = m_id;
        if (duplicatedTypeLen < 0 || duplicatedTypeLen > 256) {
            throw std::runtime_error("Invalid duplicated vehicle type length");
        }
        in.clear();                    //Reset file state
        in.seekg(startPos + std::streamoff(sizeof(int) + duplicatedTypeLen)); //Move reading position manually
        in.read((char*)&m_id, sizeof(m_id));
    } else {
        in.seekg(-static_cast<std::streamoff>(sizeof(nextLen)), std::ios::cur);
    }

    readString(m_registrationNo);
    readString(m_make);
    readString(m_model);

    // integers
    in.read((char*)&m_passengerCapacity, sizeof(m_passengerCapacity));
    in.read((char*)&m_currentPassengers, sizeof(m_currentPassengers));

    // GeoCoordinate
    double lat = 0.0;
    double lon = 0.0;
    in.read((char*)&lat, sizeof(lat));
    in.read((char*)&lon, sizeof(lon));

    if (!in.good()) {
        throw std::runtime_error("Invalid vehicle coordinate data");
    }

    m_currentPosition = GeoCoordinate(lat, lon);
}
