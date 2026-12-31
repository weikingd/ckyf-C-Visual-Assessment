#include "enemy.h"

namespace abyss {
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
     (void)ctx;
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
     (void)ctx;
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
     (void)ctx;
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
     (void)ctx;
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
     (void)ctx;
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
     (void)ctx;
}
}  // namespace abyss
