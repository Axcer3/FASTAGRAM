#pragma once
#include "core/Serializable.h"


class Entity : public Serializable {
public:
    int id() const { return id_; }
    void setId(int id) { id_ = id; }

protected:
    int id_ = 0;
};
