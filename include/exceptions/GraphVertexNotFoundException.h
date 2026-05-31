#pragma once
#include "exceptions/ContainerException.h"

class GraphVertexNotFoundException : public ContainerException {
public:
    GraphVertexNotFoundException(const CustomString& msg,
                                 const CustomString& src = "Graph",
                                 int code = 2003);

    CustomString getCategory() const override;
};