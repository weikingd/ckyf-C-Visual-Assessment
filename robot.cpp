#include "robot.h"
#include "army_manager.h"
#include "report.h"
namespace abyss 
{
    void strike(Unit* target,int damage,const std::string& attacker_id,const std::string& target_id)
    {
        int actual=target->TakeDamage(damage);
        Attack(attacker_id,target_id,actual);
        if(!target->Alive())
        {
            Die(target_id);
        }
    }
    void heroattakinglogic(BattleContext& ctx,Unit* attacker)
    {
        std::vector<Unit*> enemy=ctx.AliveOf(false);
        auto it=std::find_if(enemy.begin(),enemy.end(),[](auto a){return a->Name()=="龙灵";});
        if(it==enemy.end())
        {
            it=enemy.begin();
            if(it==enemy.end())
            {
                return;
            }
        }
        Unit* target=*it;
        strike(target,attacker->Power(),attacker->Id(),target->Id());
    }
    bool warrior::IsHero() const 
    {
        return true;
    }
    int warrior::Power() const  
    { 
        return atk_; 
    }
    void  warrior::OnTurn(BattleContext& ctx) 
    {  
        heroattakinglogic(ctx,this);
    }
    int  warrior::TakeDamage(int damage)  
    {
        damage=std::max(damage-armor,0);
        return Unit::TakeDamage(damage);
    }
    bool shield::IsHero() const
    {
        return true;
    }
    int shield::Power() const  
    { 
        return atk_; 
    }
    void shield::OnTurn(BattleContext& ctx) 
    {   
        heroattakinglogic(ctx,this);
    }
    int shield::TakeDamage(int damage)  
    {
        damage=std::max(damage-armor,0);
        return Unit::TakeDamage(damage);
    }
    bool cleric::IsHero() const
    {
        return true;
    }
    int cleric::Power() const  
    { 
        return atk_; 
    }
    void cleric::HealTeammates(BattleContext& ctx)
    {
        std::vector<Unit*> teammates=ctx.AliveOf(true);
        teammates.erase(std::find(teammates.begin(),teammates.end(),this));
        if(teammates.empty())
        {
            return;
        }
        else
        {
            if(teammates.size()==1)
            {
                teammates[0]->Heal(15);
            }
            else
            {
                ((teammates[0]->MaxHp()-teammates[0]->Hp())>(teammates[1]->MaxHp()-teammates[1]->Hp())?teammates[0]:teammates[1])->Heal(15);
            }
        }
    }
    void cleric::OnTurn(BattleContext& ctx)
    {   
        HealTeammates(ctx);
    }
    int cleric::TakeDamage(int damage)  
    {
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }
}  // namespace abyss
