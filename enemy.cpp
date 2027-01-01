#include "enemy.h"
#include "robot.h"
#include <algorithm>
namespace abyss {
void strike(Unit* target,int damage,const std::string& attacker_id,const std::string& target_id);
void enemyattackinglogic(BattleContext& ctx,Unit* attacker)
    {
        std::vector<Unit*> enemy=ctx.AliveOf(true);
        auto it=std::find_if(enemy.begin(),enemy.end(),[](auto a){return a->Name()=="布莱恩";});
        if(it==enemy.end())
        {
            it=std::min_element(enemy.begin(),enemy.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
            if(it==enemy.end())
            {
                return;
            }
        }
        Unit* target=*it;
        strike(target,attacker->Power(),attacker->Id(),target->Id());
    }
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
    enemyattackinglogic(ctx,this);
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
    enemyattackinglogic(ctx,this);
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
    enemyattackinglogic(ctx,this);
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
    enemyattackinglogic(ctx,this);
    if(second%3==0&&ctx.AliveOf(false).size()<5)
    {
        std::string id="skel"+std::to_string(i);
        i++;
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
    enemyattackinglogic(ctx,this);
}

int BoneGuard::TakeDamage(int damage)
{
    damage=(int)(damage*(1-physical_resistance));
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
    enemyattackinglogic(ctx,this);
}
bool dragon::IsHero() const
{
    return false;
}
int dragon::Power() const
{
    return formatk;
}
void dragon::OnTurn(BattleContext& ctx)
{
    Heal_and_summon(ctx);
    if(chance==0)
    {
        enemyattackinglogic(ctx,this);
    }
    second++;
    typechange(ctx); 
}
int dragon::TakeDamage(int damage)
{
    damage=(int)(damage*(1-physical_resistance));
    return Unit::TakeDamage(damage);
}
void dragon::lockon(BattleContext& ctx)
{
    std::vector<Unit*> hero=ctx.AliveOf(true);
    auto it=std::max_element(hero.begin(),hero.end(),[](auto a,auto b){return a->Hp()<b->Hp();});
    if(it==hero.end())
    {
        return;
    }
    std::string id=(*it)->Id();
    ctx.Petrify(id,2);
}
void dragon::typechange(BattleContext& ctx)
{
    second=second%12;
    if(second==0)
    {
        lockon(ctx);
        physical_resistance=0.5;
        formatk=22;
    }
    if(second==4)
    {
        lockon(ctx);
        physical_resistance=0;
        formatk=48;
    }
    if(second==8)
    {
        lockon(ctx);
        physical_resistance=0.1;
        formatk=32;
    }
}
bool soul::IsHero() const
{
    return false;
}
int soul::Power() const
{
    return atk_;
}
int soul::TakeDamage(int damage)
{
    damage=(int)(damage*(1-physical_resistance));
    return Unit::TakeDamage(damage);
}
void soul::erosion(BattleContext& ctx,bool blessed)
{
    if(!blessed)
    {
        std::vector<Unit*> heroes=ctx.AliveOf(true);
        for(const auto& p:heroes)
        {
        strike(p,20,this->Id(),p->Id());
        }
    }
}
void soul::OnTurn(BattleContext& ctx)
{
    enemyattackinglogic(ctx,this);
    erosion(ctx,blessed);
}
void dragon::Heal_and_summon(BattleContext& ctx)
{
    if(this->Hp()<=this->MaxHp()/4&&this->chance<1)
    {
        ctx.SpawnEnemyUnit(std::make_shared<soul>("soul","龙灵",true,90,28));
        this->chance++;
        this->Heal(10086);
    }
}
}  // namespace abyss
