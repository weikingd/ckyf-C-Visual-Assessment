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
        std::vector<Unit*> enemy=ctx.AliveOf(false);
        auto it=std::find_if(enemy.begin(),enemy.end(),[](auto a){return a->Name()=="深渊法师";});
        if(it==enemy.end())
        {
            it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
            if(it==enemy.end())
            {
                return;
            }
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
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
        std::vector<Unit*> enemy=ctx.AliveOf(false);
        auto it=std::find_if(enemy.begin(),enemy.end(),[](auto a){return a->Name()=="深渊法师";});
        if(it==enemy.end())
        {
            it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
            if(it==enemy.end())
            {
                return;
            }
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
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
        std::vector<Unit*> enemy=ctx.AliveOf(false);
        auto it=std::find_if(enemy.begin(),enemy.end(),[](auto a){return a->Name()=="深渊法师";});
        if(it==enemy.end())
        {
            it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
            if(it==enemy.end())
            {
                return;
            }
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    int cleric::TakeDamage(int damage)  
    {
        const int actual = std::min(damage, hp_);
        hp_ -= actual;
        return actual;
    }
}  // namespace abyss
