//
// Created by erikz on 05.12.2026.
//

#pragma once
#include <vector>
#include "Object.hh"
#include <functional>

namespace SR
{
    class Scene
    {

    public:
        Scene();

        void insert(Object& object);

        std::vector<std::reference_wrapper<Object>>& getObjects();

    private:
        std::vector<std::reference_wrapper<Object>> objects;
    };

}

