// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"

namespace abyss 
{
    class army_manager
    {
        private:
        std::vector<std::shared_ptr<Unit>> heroes;
        std::vector<std::shared_ptr<Unit>> enemies;
        public:
        void put_in(std::shared_ptr<Unit> p);
        void throw_out(const std::string& id);
        void throw_out(std::shared_ptr<Unit> p);
        const std::shared_ptr<Unit> query(const std::string& id) const;
    };
}  // namespace abyss

#endif  // ARMY_MANAGER_H_
