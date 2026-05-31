#include "exceptions/CargoCriticalException.h"
CargoCriticalException::CargoCriticalException(
    const CustomString& msg,
    const CustomString& src,
    int code)
    : VehicleException(msg, src, code)
{
}