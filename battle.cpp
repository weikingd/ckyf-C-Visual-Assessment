#include "battle.h"
#include "unit.h"
#include "enemy.h"
#include "army_manager.h"
#include "stages.h"
#include "report.h"
namespace abyss {
class battle:public BattleContext
{
    private:
    army_manager army;
    public:
    battle(army_manager& army):army(army)
    {}
    void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk)
    {
        auto p=std::make_shared<enemy>(id,name,hp,atk);
        army.put_in(p);
    }
    void SpawnEnemyUnit(std::shared_ptr<class Unit> unit)
    {
        army.put_in(unit);
    }
    std::vector<class Unit*> AliveOf(bool hero_side) override
    {
        std::vector<Unit*> result;
        const auto& team=(hero_side?army.heroes:army.enemies);
        for(const auto& p:team)
        {
            if(p->Alive())
            {
                result.push_back(p.get());
            }
        }
        return result;
    }
    void Petrify(const std::string& unit_id, int turns)
    {
        (void)unit_id;
        (void)turns;
    }
    void RunRound()
    {
        std::vector<Unit*> heroesalive=AliveOf(true);
        auto it=heroesalive.begin();
        for(;it!=heroesalive.end();it++)
        {
            (*it)->OnTurn(*this);
        }
        std::vector<Unit*> enemiesalive=AliveOf(false);
        it=enemiesalive.begin();
        for(;it!=enemiesalive.end();it++)
        {
            (*it)->OnTurn(*this);
        }
        army.clear_dead();
        auto p=std::dynamic_pointer_cast<AbyssMage>(army.query("mage"));
        if(p)
        {
            p->Healteammates(*this);
        }
    }
    bool Runbattle()
    {
        while(!army.heroes.empty()&&!army.enemies.empty())
        {
            RunRound();
        }
        return !army.heroes.empty();
    }
};
void RunAllStages()
{
    StageMark(1,"腐化前哨");
    army_manager army1;
    stage1(army1);
    battle b1(army1);
    if(!b1.Runbattle())
    {
        std::cout<<"LOSE "<<std::endl;
        return;
    }
    StageMark(2,"深渊召唤");
    army_manager army2;
    stage2(army2);
    battle b2(army2);
    if(!b2.Runbattle())
    {
        std::cout<<"LOSE "<<std::endl;
        return;
    }

}
}  // namespace abyss
