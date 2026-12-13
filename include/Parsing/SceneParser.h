#pragma once
#ifndef SCENEPARSER_H
#define SCENEPARSER_H

#include "Core/Scene.h"
#include "Math/Color.h"
#include <string>




class SceneParser
{
private:
public:
    static Scene load(const std::string &JSONFILE);
};

#endif