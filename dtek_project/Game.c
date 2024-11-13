#include <windows.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "game.h"
#include "CL_collision.h"

static bool quit = false;
static BITMAPINFO frame_bitmap_info;
static HBITMAP frame_bitmap = 0;
static HDC frame_device_context = 0;

struct Wall walls[] = {
    {200, 100, 400, 100},
    {400, 100, 400, 300},
    {400, 300, 200, 300},
    {200, 300, 200, 100}
};
const int numWalls = sizeof(walls) / sizeof(walls[0]);

struct Player player;

void InitializeFrame() {
    frame.width = FRAME_WIDTH;
    frame.height = FRAME_HEIGHT;
    frame.pixels = malloc(frame.width * frame.height * sizeof(uint32_t));

    frame_bitmap_info.bmiHeader.biSize = sizeof(frame_bitmap_info.bmiHeader);
    frame_bitmap_info.bmiHeader.biWidth = frame.width;
    frame_bitmap_info.bmiHeader.biHeight = -frame.height;
    frame_bitmap_info.bmiHeader.biPlanes = 1;
    frame_bitmap_info.bmiHeader.biBitCount = 32;
    frame_bitmap_info.bmiHeader.biCompression = BI_RGB;
    frame_device_context = CreateCompatibleDC(0);

    frame_bitmap = CreateDIBSection(frame_device_context, &frame_bitmap_info, DIB_RGB_COLORS, (void**)&frame.pixels, NULL, 0);
    SelectObject(frame_device_context, frame_bitmap);
}

struct CollisionResult checkCollision(float newX, float newZ) {
    for (int i = 0; i < numWalls; i++) {
        struct CollisionResult result = lineCircleIntersect(newX, newZ, PLAYER_RADIUS, walls[i]);
        if (result.collided) {
            return result;
        }
    }
    struct CollisionResult noCollisionResult = { false, 0.0f, 0.0f };
    return noCollisionResult;
}

void ClearFrame(uint32_t color) {
    for (int i = 0; i < frame.width * frame.height; i++) {
        frame.pixels[i] = color;
    }
}

void DrawPlayerDot() {
    int player_x = (int)player.x;
    int player_z = (int)player.z;

    if (player_x >= 0 && player_x < frame.width && player_z >= 0 && player_z < frame.height) {
        int dot_size = 3;
        for (int dx = -dot_size / 2; dx <= dot_size / 2; dx++) {
            for (int dy = -dot_size / 2; dy <= dot_size / 2; dy++) {
                int px = player_x + dx;
                int py = player_z + dy;
                if (px >= 0 && px < frame.width && py >= 0 && py < frame.height) {
                    frame.pixels[py * frame.width + px] = 0xFF0000;
                }
            }
        }
    }
}

void DrawWalls() {
    for (int i = 0; i < numWalls; i++) {
        int x1 = (int)walls[i].x1;
        int z1 = (int)walls[i].z1;
        int x2 = (int)walls[i].x2;
        int z2 = (int)walls[i].z2;

        for (int t = 0; t <= 100; t++) {
            int px = x1 + (x2 - x1) * t / 100;
            int pz = z1 + (z2 - z1) * t / 100;
            if (px >= 0 && px < frame.width && pz >= 0 && pz < frame.height) {
                frame.pixels[pz * frame.width + px] = 0x00FF00;
            }
        }
    }
}
