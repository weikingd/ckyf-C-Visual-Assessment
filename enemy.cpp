#include "enemy.h"
#include "robot.h"
#include <algorithm>
namespace abyss {
void strike(Unit* target,int damage,const std::string& attacker_id,const std::string& target_id);
bool enemy::IsHero() const
{
    return false;
}
int enemy::Power() const 
{
    return atk_;
}
void enemy::OnTurn(BattleContext& ctx) 
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
}
bool goblin::IsHero() const
{
    return false;
}
int goblin::Power() const
{
    return atk_;
}
void goblin::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
}
bool SkeletonArcher::IsHero() const
{
    return false;
}
int SkeletonArcher::Power() const
{
    return atk_;
}
void SkeletonArcher::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
}
bool AbyssMage::IsHero() const
{
    return false;
}
int AbyssMage::Power() const
{
    return atk_;
}
void AbyssMage::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    if(second%3==0&&ctx.AliveOf(false).size()<5)
    {
        std::string id="summ"+std::to_string(second);
        ctx.SpawnEnemy(id,"召唤骷髅",35,11);
    }
    second++;
}
void AbyssMage::Healteammates(BattleContext& ctx)
{
    std::vector<Unit*> teammates=ctx.AliveOf(false);
    teammates.erase(std::find(teammates.begin(),teammates.end(),this));
    if(teammates.empty())
    {
        return;
    }
    else
    {
        auto it=std::max_element(teammates.begin(),teammates.end(),[](auto a,auto b){return (a->MaxHp()-a->Hp())<(b->MaxHp()-b->Hp());});
        if(it==teammates.end())
        {
            return;
        }
        else
        {
            (*it)->Heal(14);
        }
    }
}        
bool BoneGuard::IsHero() const
{
    return false;
}
int BoneGuard::Power() const
{
    return atk_;
}
void BoneGuard::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
}
int BoneGuard::TakeDamage(int damage)
{
    damage=(int)(damage*(1-physical_resistance)+0.5);
    return Unit::TakeDamage(damage);
}
bool SummonedSkeleton::IsHero() const
{
    return false;
}
int SummonedSkeleton::Power() const
{
    return atk_;
}
void SummonedSkeleton::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
}
bool dragon::IsHero() const
{
    return false;
}
int dragon::Power() const
{
    return atk_;
}
void dragon::OnTurn(BattleContext& ctx)
{
    std::vector<Unit*> enemy=ctx.AliveOf(true);
    auto it=std::find_if(enemy.begin(),enemy.end(),[](auto p){return p->Id()=="shield";});
    if(it!=enemy.end())
    {
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
    else
    {
        it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
        if(it==enemy.end())
        {
            return;
        }
        Unit* target=*it;
        strike(target,Power(),this->Id(),target->Id());
    }
}
int dragon::TakeDamage(int damage)
{
    return Unit::TakeDamage(damage);
}
}  // namespace abyss
