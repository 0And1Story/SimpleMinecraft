/**
  * @file   atlas.h
  * @author 0And1Story
  * @date   2025-09-11
  * @brief  
  */

#ifndef _ATLAS_H_
#define _ATLAS_H_

#include "stb/stb_image.h"
#include "stb/stb_image_write.h"

#include "assets.h"
#include "block_info.h"

namespace Game {

void GenerateBlockTextureAtlas(const char* output_path) {
    struct Image {
        unsigned char* data;
        int w, h;
        int channels;
    };

    std::vector<std::vector<Image>> images;

    // Read all block textures
    stbi_set_flip_vertically_on_load(true);
    for (auto&& block_texture : BLOCK_TEXTURES_INFO) {
        std::vector<Image> block_images;
        for (auto&& path : block_texture.texture_paths) {
            Image img{};
            img.data = stbi_load((BLOCK_TEXTURE_PATH + path).c_str(), &img.w, &img.h, &img.channels, STBI_rgb_alpha);
            if (img.data == nullptr) {
                std::cerr << "Failed to load texture: " << path << std::endl;
                glfwTerminate();
                exit(EXIT_FAILURE);
            }
            img.channels = STBI_rgb_alpha; // Force RGBA
            if (img.w < BLOCK_TEXTURE_WIDTH || img.h < BLOCK_TEXTURE_HEIGHT) {
                std::cerr << "Texture too small: " << path << std::endl;
                glfwTerminate();
                exit(EXIT_FAILURE);
            }
            if (img.w > BLOCK_TEXTURE_WIDTH || img.h > BLOCK_TEXTURE_HEIGHT) {
                std::cerr << "Texture too large, clipping: " << path << std::endl;
            }
            block_images.push_back(img);
        }
        images.push_back(block_images);
    }

    // Write to buffer
    const int atlas_width = BLOCK_TEXTURE_WIDTH * BLOCK_MAXID;
    const int atlas_height = BLOCK_TEXTURE_HEIGHT * 6;

    std::vector<unsigned char> atlas_data(atlas_width * atlas_height * 4, 0);

    for (int block_id = 0; block_id < BLOCK_MAXID; block_id++) {
        const auto& block_texture = BLOCK_TEXTURES_INFO[block_id];
        const auto& block_images = images[block_id];

        for (int face = 0; face < 6; face++) {
            int img_index = 0;
            switch (block_texture.type) {
                case BlockTexture::TextureType::BLOCK_WRAP:
                    img_index = 0;
                    break;
                case BlockTexture::TextureType::BLOCK_AROUND:
                    if (face == 0) img_index = 0; // Top
                    else if (face == 1) img_index = 1; // Bottom
                    else img_index = 2; // Sides
                    break;
                case BlockTexture::TextureType::BLOCK_SEPARATE:
                    img_index = face;
                    break;
                default:
                    break;
            }
            if (img_index >= block_images.size()) {
                std::cerr << "Not enough textures for block id " << block_id << std::endl;
                glfwTerminate();
                exit(EXIT_FAILURE);
            }

            const Image& img = block_images[img_index];
            for (int y = 0; y < BLOCK_TEXTURE_HEIGHT; y++) {
                for (int x = 0; x < BLOCK_TEXTURE_WIDTH; x++) {
                    int atlas_x = block_id * BLOCK_TEXTURE_WIDTH + x;
                    int atlas_y = face * BLOCK_TEXTURE_HEIGHT + y;

                    int atlas_index = (atlas_y * atlas_width + atlas_x) * 4;
                    int img_index = (y * img.w + x) * 4;

                    std::copy(img.data + img_index, img.data + img_index + 4, atlas_data.begin() + atlas_index);
                }
            }
        }
    }

    // Save to file
    if (!stbi_write_png(output_path, atlas_width, atlas_height, 4, atlas_data.data(), atlas_width * 4)) {
        std::cerr << "Failed to write texture atlas to " << output_path << std::endl;
        glfwTerminate();
        exit(EXIT_FAILURE);
    }

    // Release images
    for (auto&& block_images : images) {
        for (auto&& img : block_images) {
            stbi_image_free(img.data);
        }
    }

    std::clog << "Atlas generated: " << output_path << std::endl;
}

}

#endif //_ATLAS_H_
