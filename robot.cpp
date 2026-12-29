#include "robot.h"

namespace abyss 
{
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
        (void)ctx;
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
        (void)ctx;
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
    void cleric::OnTurn(BattleContext& ctx)
    { 
        std::vector<Unit*> teammates=ctx.AliveOf(true);
        teammates.erase(std::find(teammates.begin(),teammates.end(),this));
        if(teammates.empty())
        {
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
    int cleric::TakeDamage(int damage)  
    {
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }
}  // namespace abyss
