// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include "stages.h"
#include "robot.h"
#include "enemy.h"
namespace abyss {
void stage1(army_manager& army)
{
    army.put_in(std::make_shared<warrior>("warrior","卡尔文"));
    army.put_in(std::make_shared<shield>("shield","布莱恩"));
    army.put_in(std::make_shared<cleric>("cleric","艾琳"));
    army.put_in(std::make_shared<goblin>("gob1"));
    army.put_in(std::make_shared<goblin>("gob2"));
    army.put_in(std::make_shared<SkeletonArcher>("a1"));
    army.put_in(std::make_shared<SkeletonArcher>("a2"));
    army.put_in(std::make_shared<SkeletonArcher>("a3"));
}
void stage2(army_manager& army)
{
    army.put_in(std::make_shared<AbyssMage>("mage"));
    army.put_in(std::make_shared<BoneGuard>("sg1"));
    army.put_in(std::make_shared<BoneGuard>("sg2"));
    army.put_in(std::make_shared<warrior>("warrior","卡尔文"));
    army.put_in(std::make_shared<shield>("shield","布莱恩"));
    army.put_in(std::make_shared<cleric>("cleric","艾琳"));
}
void stage3(army_manager& army)
{
    army.put_in(std::make_shared<dragon>("dragon"));
    army.put_in(std::make_shared<warrior>("warrior","卡尔文"));
    army.put_in(std::make_shared<shield>("shield","布莱恩"));
    army.put_in(std::make_shared<cleric>("cleric","艾琳"));
} 
// 在这里定义三关的配置

}  // namespace abyss
