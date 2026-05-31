#include "entities/Entity.h"

int Entity::s_nextId = 1;

Entity::Entity()
    : m_id(s_nextId++),
    m_createdOn(),
    m_updatedOn() {}

Entity::Entity(int id)
    : m_id(id),
    m_createdOn(),
    m_updatedOn() {}

Entity::Entity(const Entity& other)
    : m_id(other.m_id),
    m_createdOn(other.m_createdOn),
    m_updatedOn(other.m_updatedOn) {}

int Entity::getId() const {
    return m_id;
}

CustomDate Entity::getCreatedOn() const {
    return m_createdOn;
}

CustomDate Entity::getUpdatedOn() const {
    return m_updatedOn;
}

bool Entity::operator==(const Entity& o) const {
    return m_id == o.m_id;
}

bool Entity::operator<(const Entity& o) const {
    return m_id < o.m_id;
}