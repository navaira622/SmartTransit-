#pragma once    //prevent file duplication

#include "entities/Entity.h"            //gives Vehicle an ID + base behavior
#include "utilities/GeoCoordinate.h"    //stores latitude & longitude
#include "utilities/CustomString.h"     //string handling
#include "persistence/Serializable.h"   //enables file saving/loading
#include <fstream>

class Vehicle : public Entity, public Serializable {    //multiple inheritance
protected:
    CustomString m_registrationNo; //Data Members
    CustomString m_make;          //Vehicle identity info
    CustomString m_model;

    int m_passengerCapacity; // Capacity tracking
    int m_currentPassengers;

    GeoCoordinate m_currentPosition;  //Stores location (latitude + longitude)

public:
    Vehicle();    //constructor

    void configureBasicInfo(const CustomString& registrationNo,
                            const CustomString& make,
                            const CustomString& model,
                            int passengerCapacity,
                            const GeoCoordinate& position);

    // Getters
    CustomString getRegistrationNo() const;
    int getPassengerCapacity() const;
    int getCurrentPassengers() const;
    GeoCoordinate getCurrentPosition() const;

    virtual void updatePosition(const GeoCoordinate& pos);
    virtual CustomString getVehicleCategory() const = 0;

    // Abstract behavior
    virtual double getFuelCostPerKm() const = 0;          //Allows runtime polymorphism
    virtual bool performDailyCheck() = 0;
    virtual double calculateEmissions(double km) = 0;   //Forces child classes to implement it

    // Entity overrides
    CustomString toString() const override;   //Function Overriding
    CustomString getEntityType() const override;

    // Serialization File Handling
    void serialize(std::ofstream& out) const override;  //convert object to file
    void deserialize(std::ifstream& in) override;   //Read data from file and fill this object

    virtual ~Vehicle() = default;  //destroying the Vehicle object instance in memory
};