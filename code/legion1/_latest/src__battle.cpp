#include "battle.h"
#include "battle.h"
#include "unit.h"
#include "army_manager.h"
#include "robot.h"
#include "enemy.h"
#include "stages.h"
#include "report.h"
#include <unordered_map>
namespace abyss {
class battle : public BattleContext
    {
    private:
        army_manager army;
    public:
        std::unordered_map<std::string, int> petrified;
        battle(army_manager &army, std::unordered_map<std::string, int> petrified) : army(army), petrified(petrified)
        {
        }
        void SpawnEnemy(const std::string &id, const std::string &name, int hp, int atk)
        {
            auto p = std::make_shared<enemy>(id, name, hp, atk);
            army.put_in(p);
        }
        void SpawnEnemyUnit(std::shared_ptr<class Unit> unit)
        {
            army.put_in(unit);
        }
        std::vector<class Unit *> AliveOf(bool hero_side) override
        {
            std::vector<Unit *> result;
            const auto &team = (hero_side ? army.heroes : army.enemies);
            for (const auto &p : team)
            {
                if (p->Alive())
                {
                    result.push_back(p.get());
                }
            }
            return result;
        }
        void Petrify(const std::string &unit_id, int turns) override
        {
            petrified[unit_id] = turns;
        }
        void RunRound()
        {
            for(auto& p:army.enemies)
            {
                auto d=std::dynamic_pointer_cast<dragon>(p);
                if(d&&d->getChance()==1)
                {
                    for(auto& q:army.heroes)
                    {
                        q->Heal(12);
                    }
                }
            }
            bool pendingHeal = false;
            std::vector<Unit *> heroesalive = AliveOf(true);
            auto it = heroesalive.begin();
            for (; it != heroesalive.end(); it++)
            {
                if (petrified[(*it)->Id()] > 0)
                {
                    petrified[(*it)->Id()]--;
                    continue;
                }
                if ((*it)->Id() == "cleric")
                {
                    bool purified = false;
                    for (const auto &p : heroesalive)
                    {
                        if (petrified[p->Id()] > 0)
                        {
                            petrified[p->Id()] = 0;
                            purified = true;
                        }
                    }
                    if (purified)
                    {
                        continue;
                    }
                    pendingHeal = true;

                    for (const auto &p : heroesalive)
                    {
                        if (p != *it && p->Hp() < p->MaxHp())
                        {
                            pendingHeal = false;
                            break;
                        }
                    }

                    if (pendingHeal)
                    {
                        continue;
                    }
                }
                (*it)->OnTurn(*this);
            }
            std::vector<Unit *> enemiesalive = AliveOf(false);
            it = enemiesalive.begin();
            for (; it != enemiesalive.end(); it++)
            {
                (*it)->OnTurn(*this);
            }
            army.clear_dead();
            auto p = std::dynamic_pointer_cast<AbyssMage>(army.query("mage"));
            if (p)
            {
                p->Healteammates(*this);
            }
            auto q = std::dynamic_pointer_cast<cleric>(army.query("cleric"));
            if (q && pendingHeal)
            {
                q->HealTeammates(*this);
            }
        }
        bool Runbattle()
        {
            while (!army.heroes.empty() && !army.enemies.empty())
            {
                RunRound();
            }
            return !army.heroes.empty();
        }
    };
    void RunAllStages()
    {
        StageMark(1, "腐化前哨");
        army_manager army1;
        std::unordered_map<std::string, int> petrified1;
        stage1(army1);
        battle b1(army1, petrified1);
        if (!b1.Runbattle())
        {
            std::cout << "LOSE " << std::endl;
            return;
        }
        StageMark(2, "深渊召唤");
        army_manager army2;
        std::unordered_map<std::string, int> petrified2;
        stage2(army2);
        battle b2(army2, petrified2);
        if (!b2.Runbattle())
        {
            std::cout << "LOSE " << std::endl;
            return;
        }
        StageMark(3, "深渊巨龙");
        army_manager army3;
        std::unordered_map<std::string, int> petrified3;
        stage3(army3);
        battle b3(army3, petrified3);
        if (!b3.Runbattle())
        {
            std::cout << "LOSE " << std::endl;
            return;
        }
        std::cout << "WIN " << std::endl;
    }
// 在这里实现三关的主循环

}  // namespace abyss
