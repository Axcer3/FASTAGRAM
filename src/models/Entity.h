#pragma once
#include "core/Serializable.h"

// Base of every stored model: an object with a numeric id. Records refer to
// each other by id, never by pointer, so files stay valid between runs.
class Entity : public Serializable {
public:
    int id() const { return id_; }
    void setId(int id) { id_ = id; }

protected:
    int id_ = 0;
};
