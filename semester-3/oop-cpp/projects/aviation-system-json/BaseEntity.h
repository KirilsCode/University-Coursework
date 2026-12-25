#ifndef BASEENTITY_H
#define BASEENTITY_H

#include <string>
using std::string;

class BaseEntity {
public:
    virtual string toString() const = 0;
    virtual ~BaseEntity() = default;
};

#endif