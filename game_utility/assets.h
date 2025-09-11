/**
  * @file   assets.h
  * @author 0And1Story
  * @date   2025-09-10
  * @brief  
  */

#ifndef _ASSETS_H_
#define _ASSETS_H_

namespace Game {

const std::string BLOCK_TEXTURE_PATH = "./.minecraft/assets/minecraft/textures/blocks/";
const int BLOCK_MAXID = 5;

const std::string BLOCK_TEXTURES[BLOCK_MAXID] = {
    "bedrock.png",
    "stone.png",
    "grass_top.png",
    "dirt.png",
    "diamond_block.png"
};

OpenGL::Texture block_textures[BLOCK_MAXID];

void LoadBlockTextures() {
    for (int i = 0; i < BLOCK_MAXID; i++) {
        block_textures[i].LoadFromFile((BLOCK_TEXTURE_PATH + BLOCK_TEXTURES[i]).c_str());
        block_textures[i].SetTexParameteri(GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        block_textures[i].SetTexParameteri(GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    }
}

void ReleaseBlockTextures() {
    for (auto & block_texture : block_textures) {
        block_texture.Release();
    }
}

}

#endif //_ASSETS_H_
