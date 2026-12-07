#include <gtest/gtest.h>

#include <cstdio>
#include <memory>

#include "ArmorDecorator.h"
#include "Battery.h"
#include "Direction.h"
#include "DroneSpawner.h"
#include "GPS.h"
#include "Map.h"
#include "Swarm_manager.h"
#include "Wall.h"
#include "FileManager.h"

// ---------- Battery ----------

TEST(Battery, DischargeReducesLevelBy25) {
    Battery b(26.0);
    b.discharge();
    EXPECT_DOUBLE_EQ(b.getBatteryLevel(), 1.0);
}

TEST(Battery, LevelNeverGoesNegative) {
    Battery b(26.0);
    b.discharge();
    b.discharge();
    EXPECT_DOUBLE_EQ(b.getBatteryLevel(), 0.0);
}

// ---------- GPS ----------

TEST(GPS, MoveUpDecreasesY) {
    GPS g(5, 6);
    g.move(Direction::Up);
    EXPECT_EQ(g.getX(), 5);
    EXPECT_EQ(g.getY(), 5);
}

TEST(GPS, CannotGoBelowZeroOnX) {
    GPS g(5, 6);
    for (int i = 0; i < 10; i++) g.move(Direction::Left);
    EXPECT_EQ(g.getX(), 0);
}

// ---------- Map (mediator) ----------

TEST(Map, MoveToEmptyCellIsAllowed) {
    auto m = std::make_shared<Map>(5, 5);
    DroneSpawner ds(m.get());
    auto d = ds.createScout(1, 1);
    m->registerEntity(d.get());

    EXPECT_TRUE(m->notifyMove(d.get(), 1, 2));
    EXPECT_EQ(m->getEntity(1, 2), d.get());
    EXPECT_EQ(m->getEntity(1, 1), nullptr);
}

TEST(Map, MoveOutOfBoundsIsBlocked) {
    auto m = std::make_shared<Map>(5, 5);
    DroneSpawner ds(m.get());
    auto d = ds.createAttacker(4, 4);
    m->registerEntity(d.get());

    EXPECT_FALSE(m->notifyMove(d.get(), 6, 4));
    EXPECT_FALSE(m->notifyMove(d.get(), -1, 4));
}

TEST(Map, CollisionDestroysBothEntities) {
    auto m = std::make_shared<Map>(10, 10);
    DroneSpawner ds(m.get());
    auto d = ds.createDefender(1, 5);
    auto w = std::make_unique<Wall>(2, 5);
    m->registerEntity(d.get());
    m->registerEntity(w.get());

    EXPECT_FALSE(m->notifyMove(d.get(), 2, 5));
    EXPECT_FALSE(d->getStatus());
    EXPECT_FALSE(w->getStatus());
}

TEST(Map, RegisteringTwoEntitiesInOneCellThrows) {
    auto m = std::make_shared<Map>(5, 5);
    Wall a(2, 2);
    Wall b(2, 2);
    m->registerEntity(&a);
    EXPECT_THROW(m->registerEntity(&b), std::runtime_error);
}

// ---------- Drone ----------

TEST(Drone, MovesOneCellTowardTargetAndSpendsBattery) {
    auto m = std::make_shared<Map>(3, 3);
    DroneSpawner ds(m.get());
    auto d = ds.createScout(1, 1);
    m->registerEntity(d.get());

    ASSERT_TRUE(d->setTarget(1, 2));
    d->update();

    EXPECT_EQ(d->get_X(), 1);
    EXPECT_EQ(d->get_Y(), 2);
    EXPECT_EQ(d->getBatteryLevel(), 275);  // scout starts at 300, -25 per step
}

TEST(Drone, DiagonalTargetIsRejected) {
    auto m = std::make_shared<Map>(5, 5);
    DroneSpawner ds(m.get());
    auto d = ds.createScout(1, 1);
    EXPECT_FALSE(d->setTarget(3, 3));
}

TEST(Drone, DoesNotMoveWithEmptyBattery) {
    auto m = std::make_shared<Map>(5, 5);
    DroneSpawner ds(m.get());
    auto d = ds.createScout(1, 1, 0.0);
    m->registerEntity(d.get());

    ASSERT_TRUE(d->setTarget(1, 3));
    d->update();
    EXPECT_EQ(d->get_Y(), 1);
}

// ---------- ArmorDecorator ----------

TEST(ArmorDecorator, AbsorbsFirstHitAndBreaksOnSecond) {
    auto m = std::make_shared<Map>(5, 5);
    DroneSpawner ds(m.get());
    ArmorDecorator armored(ds.createScout(1, 1));

    EXPECT_EQ(armored.draw(), "[H]");

    armored.toBreak();
    EXPECT_TRUE(armored.getStatus());
    EXPECT_EQ(armored.draw(), " S ");

    armored.toBreak();
    EXPECT_FALSE(armored.getStatus());
}

// ---------- Serialization ----------

TEST(Wall, SerializeWritesBothCoordinates) {
    Wall w(3, 7);
    EXPECT_EQ(w.serialize(), "Wall 3 7\n");
}

TEST(FileManager, SaveThenLoadRestoresEntities) {
    const char* path = "test_swarm_info.txt";

    {
        auto m = std::make_shared<Map>(10, 10);
        DroneSpawner ds(m.get());
        Swarm_manager sm;

        auto scout = ds.createScout(1, 1);
        auto wall = std::make_unique<Wall>(3, 7);
        m->registerEntity(scout.get());
        m->registerEntity(wall.get());
        sm.addEntity(std::move(scout));
        sm.addEntity(std::move(wall));

        FileManager(path).save(sm);
    }

    auto m = std::make_shared<Map>(10, 10);
    DroneSpawner ds(m.get());
    Swarm_manager sm;
    FileManager(path).load(sm, ds, m);

    EXPECT_EQ(sm.getSwarm().size(), 2u);
    ASSERT_NE(m->getEntity(1, 1), nullptr);
    ASSERT_NE(m->getEntity(3, 7), nullptr);
    EXPECT_EQ(m->getEntity(3, 7)->serialize(), "Wall 3 7\n");

    std::remove(path);
}
