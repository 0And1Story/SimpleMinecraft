/**
  * @file   block_info.h
  * @author 0And1Story
  * @date   2025-09-11
  * @brief  
  */

#ifndef _BLOCK_INFO_H_
#define _BLOCK_INFO_H_

namespace Game {

const std::string BLOCK_TEXTURE_PATH = "./.minecraft/assets/minecraft/textures/blocks/";
constexpr int BLOCK_MAXID = 5;

constexpr int BLOCK_TEXTURE_WIDTH = 16;
constexpr int BLOCK_TEXTURE_HEIGHT = 16;

const int CHUNK_LOAD_RADIUS = 8;

struct BlockTexture {
    enum class TextureType {
        NONE,
        BLOCK_WRAP,
        BLOCK_AROUND,
        BLOCK_SEPARATE
    };

    TextureType type;
    std::vector<std::string> texture_paths;

    BlockTexture() : type(TextureType::NONE), texture_paths() {}

    /**
     * BLOCK_WRAP: 1 texture for all sides
     * BLOCK_AROUND: 1 texture for top, 1 for bottom, 1 for sides
     * BLOCK_SEPARATE: 6 textures for each side (top, bottom, left, right, front, back)
     */
    BlockTexture(TextureType type, const std::vector<std::string>& paths) : type(type), texture_paths(paths) {}
};

const BlockTexture BLOCK_TEXTURES_INFO[BLOCK_MAXID] = {
        BlockTexture(BlockTexture::TextureType::BLOCK_WRAP, {"bedrock.png"}),
        BlockTexture(BlockTexture::TextureType::BLOCK_WRAP, {"stone.png"}),
        BlockTexture(BlockTexture::TextureType::BLOCK_AROUND, {"grass_top.png", "dirt.png", "grass_side.png"}),
        BlockTexture(BlockTexture::TextureType::BLOCK_WRAP, {"dirt.png"}),
        BlockTexture(BlockTexture::TextureType::BLOCK_WRAP, {"diamond_block.png"})
};

}

#endif //_BLOCK_INFO_H_
