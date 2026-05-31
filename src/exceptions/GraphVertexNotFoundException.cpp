#include "exceptions/GraphVertexNotFoundException.h"

GraphVertexNotFoundException::GraphVertexNotFoundException(const CustomString& msg,
                                                           const CustomString& src,
                                                           int code)
    : ContainerException(msg, src, code) {}

CustomString GraphVertexNotFoundException::getCategory() const {
    return "GraphVertexNotFoundException";
}