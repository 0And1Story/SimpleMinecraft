/**
  * @file   assets.h
  * @author 0And1Story
  * @date   2025-09-10
  * @brief  
  */

#ifndef _ASSETS_H_
#define _ASSETS_H_

#include "atlas.h"
#include "block.h"
#include "block_info.h"

namespace Game {

OpenGL::Texture block_textures_atlas;

void LoadBlockTextures() {
    GenerateBlockTextureAtlas((BLOCK_TEXTURE_PATH + "atlas.png").c_str());
    block_textures_atlas.LoadFromFile((BLOCK_TEXTURE_PATH + "atlas.png").c_str());
    block_textures_atlas.SetTexParameteri(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    block_textures_atlas.SetTexParameteri(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
}

void ReleaseBlockTextures() {
    block_textures_atlas.Release();
}

}

#endif //_ASSETS_H_
