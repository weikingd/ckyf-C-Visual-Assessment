#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {
class enemy:public Unit
{
    public:
    enemy(std::string id, std::string name="敌人", int hp=55, int atk=16):Unit(std::move(id),std::move(name),hp,atk)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
   
};
class goblin:public Unit
{
    public:
    goblin(std::string id, std::string name="哥布林", int hp=55, int atk=16):Unit(std::move(id),std::move(name),hp,atk)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
};
class SkeletonArcher:public Unit
{   
    public:
    SkeletonArcher(std::string id, std::string name="骷髅弓箭手", int hp=40, int atk=12):Unit(std::move(id),std::move(name),hp,atk)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
};
class AbyssMage:public Unit
{   
    private:
    int second=0;
    std::vector<std::shared_ptr<Unit>> summ;
    public:
    AbyssMage(std::string id, std::string name="深渊法师", int hp=130, int atk=15):Unit(std::move(id),std::move(name),hp,atk)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    void Healteammates(BattleContext& ctx);
};
class BoneGuard:public Unit
{   
    private:
    double physical_resistance;
    public:
    BoneGuard(std::string id, std::string name="骨甲卫士", int hp=75, int atk=18,double physical_resistance=0.30):Unit(std::move(id),std::move(name),hp,atk),physical_resistance(physical_resistance)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};
class SummonedSkeleton:public Unit
{   
    public:
    SummonedSkeleton(std::string id, std::string name="召唤骷髅", int hp=35, int atk=11):Unit(std::move(id),std::move(name),hp,atk)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
};
class dragon:public Unit
{   
    public:
    dragon(std::string id, std::string name="深渊巨龙", int hp=360, int atk=32):Unit(std::move(id),std::move(name),hp,atk)
    {}
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};
}  // namespace abyss

#endif  // ENEMY_H_
