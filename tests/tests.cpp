#include "gtest/gtest.h"
#include "location/Location.h"
#include "factory/NPCFactory.h"
#include "combat/CombatVisitor.h"
#include "observer/Observer.h"

#include <cmath>
#include <iostream>

class MockObserver : public Observer {
public:
    int updateCount = 0;
    std::string lastKiller = "";
    std::string lastVictim = "";

    void update(const std::string& killerName, const std::string& victimName) override {
        updateCount++;
        lastKiller = killerName;
        lastVictim = victimName;
    }
};

class BalagurTest : public ::testing::Test {
protected:
    std::shared_ptr<NPCFactory> factory;
    std::shared_ptr<MockObserver> mockObserver;
    Location* location;

    void SetUp() override {
        factory = std::make_shared<BalagurFateNPCFactory>();
        location = new Location(factory); 
        mockObserver = std::make_shared<MockObserver>();
        location->attach(mockObserver);
    }

    void TearDown() override {
        delete location;
    }

    void addNPC(const std::string& type, int x, int y, const std::string& name) {
        location->addNPC(type, x, y, name);
    }
};

TEST_F(BalagurTest, FactoryCreatesCorrectTypes) {
    auto trader = factory->createNPC("Trader", 10, 10, "Rob");
    ASSERT_NE(trader, nullptr);
    EXPECT_EQ(trader->getType(), "Trader");

    auto druid = factory->createNPC("Druid", 20, 20, "Willow");
    ASSERT_NE(druid, nullptr);
    EXPECT_EQ(druid->getType(), "Druid");

    auto orc = factory->createNPC("Orc", 30, 30, "Grash");
    ASSERT_NE(orc, nullptr);
    EXPECT_EQ(orc->getType(), "Orc");
}

TEST_F(BalagurTest, FactoryHandlesSerialization) {
    std::string serialized = "Trader 100 200 Bob";
    
    auto npc = factory->createNPC(serialized);
    ASSERT_NE(npc, nullptr);
    
    EXPECT_EQ(npc->getType(), "Trader");
    EXPECT_EQ(npc->getX(), 100);
    EXPECT_EQ(npc->getY(), 200);
    EXPECT_EQ(npc->getName(), "Bob");
    
    EXPECT_EQ(npc->serialize(), serialized);
}

TEST_F(BalagurTest, LocationSaveLoadFunctionality) {
    addNPC("Trader", 10, 10, "T1");
    addNPC("Orc", 20, 20, "O1");
    
    location->save();
    
    Location newLocation(factory);
    newLocation.load();
}

TEST_F(BalagurTest, OrcKillsEveryone) {
    addNPC("Orc", 10, 10, "KillerOrc");
    addNPC("Trader", 10, 10, "VictimTrader");
    
    location->startCombat(1.0);
    
    EXPECT_EQ(mockObserver->updateCount, 1);
    EXPECT_EQ(mockObserver->lastKiller, "KillerOrc");
    EXPECT_EQ(mockObserver->lastVictim, "VictimTrader");
}

TEST_F(BalagurTest, TraderKillsDruid) {
    addNPC("Trader", 100, 100, "RichTrader");
    addNPC("Druid", 100, 100, "PoorDruid");
    
    location->startCombat(0.1);
    
    EXPECT_EQ(mockObserver->updateCount, 1);
    EXPECT_EQ(mockObserver->lastKiller, "RichTrader");
    EXPECT_EQ(mockObserver->lastVictim, "PoorDruid");
}

TEST_F(BalagurTest, DruidDoesNotKill) {
    addNPC("Druid", 50, 50, "GentleDruid");
    addNPC("Orc", 50, 50, "ToughOrc");
    
    location->startCombat(0.1);
    
    EXPECT_EQ(mockObserver->updateCount, 1);
    EXPECT_EQ(mockObserver->lastKiller, "ToughOrc");
    EXPECT_EQ(mockObserver->lastVictim, "GentleDruid");
}

TEST_F(BalagurTest, CombatRangeCheck) {
    addNPC("Orc", 0, 0, "NearOrc");
    addNPC("Trader", 100, 100, "FarTrader");
    
    location->startCombat(10.0);
    
    EXPECT_EQ(mockObserver->updateCount, 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}