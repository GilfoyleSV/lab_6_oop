#pragma once
#include "../location/NPC.h"
#include "../observer/Observer.h"
#include <cmath>

class CombatVisitor {
protected:
    double combatRange;
    Subject* subject;

public:
    CombatVisitor(double range, Subject* s) : combatRange(range), subject(s) {}
    virtual ~CombatVisitor() = default;

    bool isInRange(NPC* npc1, NPC* npc2) const {
        double dx = npc1->getX() - npc2->getX();
        double dy = npc1->getY() - npc2->getY();
        return std::sqrt(dx * dx + dy * dy) <= combatRange;
    }

    virtual bool visit(Trader* self, NPC* other) = 0;
    virtual bool visit(Druid* self, NPC* other) = 0;
    virtual bool visit(Orc* self, NPC* other) = 0;
};

class CombatEngine : public CombatVisitor {
public:
    CombatEngine(double range, Subject* s) : CombatVisitor(range, s) {}

    bool visit(Trader* self, NPC* other) override;

    bool visit(Druid* self, NPC* other) override;

    bool visit(Orc* self, NPC* other) override;
};