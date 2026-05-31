#ifndef TRANSITRUNTIMEEXCEPTION_H
#define TRANSITRUNTIMEEXCEPTION_H

#include "exceptions/TransitException.h"

class TransitRuntimeException : public TransitException
{
public:
    TransitRuntimeException(const CustomString& msg,
                            const CustomString& src,
                            int code);

    CustomString getCategory() const override;
};

#endif