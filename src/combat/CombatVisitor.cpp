#include "combat/CombatVisitor.h"
#include <iostream>

bool Trader::accept(CombatVisitor* visitor, NPC* other) {
    return visitor->visit(this, other);
}

bool Druid::accept(CombatVisitor* visitor, NPC* other) {
    return visitor->visit(this, other);
}

bool Orc::accept(CombatVisitor* visitor, NPC* other) {
    return visitor->visit(this, other);
}


bool CombatEngine::visit(Trader* self, NPC* other) {
    if (!isInRange(self, other)) return false;

    if (other->getType() == "Druid") {
        subject->notify(self->getName(), other->getName());
        return true;
    }
    return false;
}

bool CombatEngine::visit(Druid* self, NPC* other) {
    return false;
}

bool CombatEngine::visit(Orc* self, NPC* other) {
    if (!isInRange(self, other)) return false;

    subject->notify(self->getName(), other->getName());
    return true;
}