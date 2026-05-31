#include "entities/TransitAsset.h"

TransitAsset::TransitAsset()
    : m_purchaseValue(0), m_currentValue(0),
      m_status(AssetStatus::ACTIVE) {}

TransitAsset::TransitAsset(const CustomString& code,
                           const CustomDate& purchaseDate,
                           double purchaseValue,
                           GeoCoordinate location)
{
    m_assetCode = code;
    m_purchaseDate = purchaseDate;
    m_purchaseValue = purchaseValue;
    m_currentValue = purchaseValue;
    m_location = location;
    m_status = AssetStatus::ACTIVE;
}

TransitAsset::TransitAsset(const TransitAsset& other)
    : Entity(other)
{
    m_assetCode = other.m_assetCode;
    m_purchaseDate = other.m_purchaseDate;
    m_purchaseValue = other.m_purchaseValue;
    m_currentValue = other.m_currentValue;
    m_status = other.m_status;
    m_location = other.m_location;
}

void TransitAsset::depreciate(int years) {
    m_currentValue *= (1.0 - 0.1 * years);
    if (m_currentValue < 0) m_currentValue = 0;
}

double TransitAsset::getCurrentValue() const {
    return m_currentValue;
}

void TransitAsset::scheduleMaintenance() {
    m_status = AssetStatus::UNDER_MAINTENANCE;
}

void TransitAsset::decommission() {
    m_status = AssetStatus::DECOMMISSIONED;
}

int TransitAsset::getDaysInService() const {
    return CustomDate::today() - m_purchaseDate;
}

CustomString TransitAsset::getAssetCode() const {
    return m_assetCode;
}

bool TransitAsset::operator<(const TransitAsset& other) const {
    return m_purchaseValue < other.m_purchaseValue;
}

int TransitAsset::operator-(const TransitAsset& other) const {
    return m_purchaseDate - other.m_purchaseDate;
}

CustomString TransitAsset::toString() const {
    return m_assetCode;
}

CustomString TransitAsset::getEntityType() const {
    return "TransitAsset";
}

void TransitAsset::serialize(std::ofstream& out) const {
    int len = m_assetCode.length();
    out.write(reinterpret_cast<const char*>(&len), sizeof(len));
    out.write(m_assetCode.c_str(), len);
    int d = m_purchaseDate.getDay(), m = m_purchaseDate.getMonth(), y = m_purchaseDate.getYear();
    out.write(reinterpret_cast<const char*>(&d), sizeof(d));
    out.write(reinterpret_cast<const char*>(&m), sizeof(m));
    out.write(reinterpret_cast<const char*>(&y), sizeof(y));
    out.write(reinterpret_cast<const char*>(&m_purchaseValue), sizeof(m_purchaseValue));
    out.write(reinterpret_cast<const char*>(&m_currentValue), sizeof(m_currentValue));
    int status = static_cast<int>(m_status);
    out.write(reinterpret_cast<const char*>(&status), sizeof(status));
    double lat = m_location.getLatitude(), lon = m_location.getLongitude();
    out.write(reinterpret_cast<const char*>(&lat), sizeof(lat));
    out.write(reinterpret_cast<const char*>(&lon), sizeof(lon));
}

void TransitAsset::deserialize(std::ifstream& in) {
    int len = 0;
    in.read(reinterpret_cast<char*>(&len), sizeof(len));
    char* buffer = new char[len + 1];
    in.read(buffer, len);
    buffer[len] = '\0';
    m_assetCode = CustomString(buffer);
    delete[] buffer;
    int d, m, y;
    in.read(reinterpret_cast<char*>(&d), sizeof(d));
    in.read(reinterpret_cast<char*>(&m), sizeof(m));
    in.read(reinterpret_cast<char*>(&y), sizeof(y));
    m_purchaseDate = CustomDate(d, m, y);
    in.read(reinterpret_cast<char*>(&m_purchaseValue), sizeof(m_purchaseValue));
    in.read(reinterpret_cast<char*>(&m_currentValue), sizeof(m_currentValue));
    int status;
    in.read(reinterpret_cast<char*>(&status), sizeof(status));
    m_status = static_cast<AssetStatus>(status);
    double lat, lon;
    in.read(reinterpret_cast<char*>(&lat), sizeof(lat));
    in.read(reinterpret_cast<char*>(&lon), sizeof(lon));
    m_location = GeoCoordinate(lat, lon);
}
