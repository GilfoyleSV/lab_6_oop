#pragma once
#include <iostream>
#include <string>
#include <memory>
#include <sstream>

class CombatVisitor;

class NPC {
protected:
    int x, y;
    std::string name;

public:
    NPC(int x, int y, const std::string& name) : x(x), y(y), name(name) {}
    virtual ~NPC() = default;

    // Геттеры
    int getX() const { return x; }
    int getY() const { return y; }
    const std::string& getName() const { return name; }

    virtual std::string getType() const = 0;

    virtual std::string serialize() const {
        std::stringstream ss;
        ss << getType() << " " << x << " " << y << " " << name;
        return ss.str();
    }

    virtual bool accept(CombatVisitor* visitor, NPC* other) = 0;

    void print() const {
        std::cout << getType() << " (" << name << "): [" << x << ", " << y << "]";
    }
};

class Trader : public NPC {
public:
    Trader(int x, int y, const std::string& name) : NPC(x, y, name) {}
    std::string getType() const override { return "Trader"; }
    bool accept(CombatVisitor* visitor, NPC* other) override;
};

class Druid : public NPC {
public:
    Druid(int x, int y, const std::string& name) : NPC(x, y, name) {}
    std::string getType() const override { return "Druid"; }
    bool accept(CombatVisitor* visitor, NPC* other) override;
};

class Orc : public NPC {
public:
    Orc(int x, int y, const std::string& name) : NPC(x, y, name) {}
    std::string getType() const override { return "Orc"; }
    bool accept(CombatVisitor* visitor, NPC* other) override;
};