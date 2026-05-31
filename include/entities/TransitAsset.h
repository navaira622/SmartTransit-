#pragma once

#include <fstream>

#include "entities/Entity.h"
#include "utilities/CustomString.h"
#include "utilities/CustomDate.h"
#include "utilities/GeoCoordinate.h"

enum class AssetStatus {
    ACTIVE,
    UNDER_MAINTENANCE,
    DECOMMISSIONED
};

class TransitAsset : public Entity {
protected:
    CustomString m_assetCode;
    CustomDate m_purchaseDate;
    double m_purchaseValue;
    double m_currentValue;
    AssetStatus m_status;
    GeoCoordinate m_location;

public:
    TransitAsset();

    TransitAsset(const CustomString& code,
                 const CustomDate& purchaseDate,
                 double purchaseValue,
                 GeoCoordinate location);

    TransitAsset(const TransitAsset& other);

    virtual ~TransitAsset() = default;

    // core logic
    void depreciate(int years);
    double getCurrentValue() const;
    void scheduleMaintenance();
    void decommission();
    int getDaysInService() const;

    // getters
    CustomString getAssetCode() const;

    // operators
    bool operator<(const TransitAsset& other) const;
    int operator-(const TransitAsset& other) const;

    // entity overrides
    CustomString toString() const override;
    CustomString getEntityType() const override;
    void serialize(std::ofstream& out) const override;
    void deserialize(std::ifstream& in) override;
};