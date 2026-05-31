#include "entities/RefrigeratedTruck.h"
#include "exceptions/CargoCriticalException.h"

RefrigeratedTruck::RefrigeratedTruck()
    : FreightTruck(),
      m_targetTempCelsius(0),
      m_currentTempCelsius(0) {}

RefrigeratedTruck::RefrigeratedTruck(double target, double current)
    : FreightTruck(),
      m_targetTempCelsius(target),
      m_currentTempCelsius(current) {}

CustomString RefrigeratedTruck::getVehicleCategory() const {
    return "RefrigeratedTruck";
}

bool RefrigeratedTruck::performDailyCheck() {
    return FreightTruck::performDailyCheck();
}

double RefrigeratedTruck::calculateEmissions(double km) {
    return FreightTruck::calculateEmissions(km);
}

double RefrigeratedTruck::getFuelCostPerKm() const {
    return FreightTruck::getFuelCostPerKm();
}

void RefrigeratedTruck::checkTempAlert() const {
    if (m_currentTempCelsius > m_targetTempCelsius + 5 ||
        m_currentTempCelsius < m_targetTempCelsius - 5) {
        throw CargoCriticalException();
    }
}
