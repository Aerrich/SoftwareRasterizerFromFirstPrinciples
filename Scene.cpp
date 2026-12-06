//
// Created by erikz on 05.12.2026.
//

#include "Scene.hh"


namespace SR
{

    Scene::Scene()
    {

    }

    void Scene::insert(Object& object)
    {
        objects.push_back(std::ref(object));
    }

    std::vector<std::reference_wrapper<Object>>& Scene::getObjects()
    {
        return objects;
    }
}
