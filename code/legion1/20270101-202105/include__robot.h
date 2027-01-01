// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {
class warrior:public Unit
{
    private:
    int armor;
    public:
    warrior(std::string id, std::string name, int hp=150, int atk=24,int armor=2):Unit(std::move(id),std::move(name),hp,atk),armor(armor)
    {};
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};
class shield:public Unit
{
    private:
    int armor;
    public:
    shield(std::string id, std::string name, int hp=180, int atk=11,int armor=4):Unit(std::move(id),std::move(name),hp,atk),armor(armor)
    {};
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};
class cleric:public Unit
{
    public:
    cleric(std::string id, std::string name, int hp=130, int atk=4):Unit(std::move(id),std::move(name),hp,atk)
    {};
    bool IsHero() const override;
    int Power() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;
    void HealTeammates(BattleContext& ctx);
};

// 在这里声明你的三个我方单位类

}  // namespace abyss

#endif  // ROBOT_H_
