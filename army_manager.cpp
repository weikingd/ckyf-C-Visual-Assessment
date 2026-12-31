#include "army_manager.h"

namespace abyss {

void army_manager::put_in(std::shared_ptr<Unit> p)
{
    if(p->IsHero())
    {
        heroes.push_back(p);
    }
    else
    {
        enemies.push_back(p);
    }
}
    void army_manager::throw_out(std::shared_ptr<Unit> p)
    {
        if(!p)
        {
            return;
        }
        if(p->IsHero())
        {
            auto it=std::find(heroes.begin(),heroes.end(),p);
            if(it!=heroes.end())
            {
                heroes.erase(it);
            }
        }
        else
        {
            auto it=std::find(enemies.begin(),enemies.end(),p);
            if (it!=enemies.end())
            {
                enemies.erase(it);   
            }
        }
    }
    const std::shared_ptr<Unit> army_manager::query(const std::string& id) const
    {
        auto it1=std::find_if(heroes.begin(),heroes.end(),[&id](const auto& p){return p->Id()==id;});
        if(it1!=heroes.end())
        {
            return *it1;
        }
        auto it2=std::find_if(enemies.begin(),enemies.end(),[&id](const auto& p){return p->Id()==id;});
        if(it2!=enemies.end())
        {
            return *it2;
        }
        return nullptr;
    }
    void army_manager::throw_out(const std::string& id)
    {
        throw_out(query(id));
    }
}// namespace abyss
