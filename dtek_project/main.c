#define UNICODE
#define _UNICODE
#include <windows.h>
#include <stdint.h>
#include <stdbool.h>
#include "level_data.h"
#include "texture_data.h"
#include "engine.h"

static bool quit = false;

struct {
    int width;
    int height;
    uint32_t* pixels;
} frame = { 0 };

bool keyboard[256] = { 0 };

LRESULT CALLBACK WindowProcessMessage(HWND, UINT, WPARAM, LPARAM);

static BITMAPINFO frame_bitmap_info;
static HBITMAP frame_bitmap = 0;
static HDC frame_device_context = 0;

void input(void)
{
    if (keyboard['W'])
    {
        player.z += cosf(player.angle) * player.speed;
        player.x -= sinf(player.angle) * player.speed;
    }
    if (keyboard['S'])
    {
        player.z -= cosf(player.angle) * player.speed;
        player.x += sinf(player.angle) * player.speed;
    }

    if (keyboard['A'])
    {
        player.z -= sinf(player.angle) * player.speed;
        player.x -= cosf(player.angle) * player.speed;
    }
    if (keyboard['D'])
    {
        player.z += sinf(player.angle) * player.speed;
        player.x += cosf(player.angle) * player.speed;
    }

    static float angular_speed = 0.02f;

    if (keyboard[VK_RIGHT])
    {
        player.angle -= angular_speed;
    }
    if (keyboard[VK_LEFT])
    {
        player.angle += angular_speed;
    }
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, PSTR pCmdLine, int nCmdShow)
{
    const wchar_t window_class_name[] = L"My Window Class";
    static WNDCLASS window_class = { 0 };
    window_class.lpfnWndProc = WindowProcessMessage;
    window_class.hInstance = hInstance;
    window_class.lpszClassName = window_class_name;
    RegisterClass(&window_class);

    frame_bitmap_info.bmiHeader.biSize = sizeof(frame_bitmap_info.bmiHeader);
    frame_bitmap_info.bmiHeader.biPlanes = 1;
    frame_bitmap_info.bmiHeader.biBitCount = 32;
    frame_bitmap_info.bmiHeader.biCompression = BI_RGB;
    frame_device_context = CreateCompatibleDC(0);

    static HWND window_handle;
    window_handle = CreateWindow(window_class_name, L"DTEK Project", WS_OVERLAPPEDWINDOW | WS_VISIBLE, 0, 0, WIDTH * 4, HEIGHT * 4, NULL, NULL, hInstance, NULL);

    if (window_handle == NULL)
    { 
        return -1;
    }

    uint8_t* vga_buffer = malloc(WIDTH * HEIGHT);

    make_level();

    while (!quit)
    {
        input();
        render(vga_buffer, player, walls);

        static MSG message = { 0 };
        while (PeekMessage(&message, NULL, 0, 0, PM_REMOVE))
        { 
            DispatchMessage(&message);
        }

        uint32_t frame_index = 0;

        for (uint32_t y = 0; y < frame.height; ++y)
        {
            for (uint32_t x = 0; x < frame.width; ++x)
            {
                uint8_t byte = vga_buffer[(y / 4) * WIDTH + (x / 4)];
                uint32_t color = palette[byte];

                frame.pixels[frame_index++] = color;
            }
        }

        InvalidateRect(window_handle, NULL, FALSE);
        UpdateWindow(window_handle);
    }

    return 0;
}

LRESULT CALLBACK WindowProcessMessage(HWND window_handle, UINT message, WPARAM wParam, LPARAM lParam)
{
    static bool has_focus = true;

    switch (message)
    {
        case WM_QUIT:
        case WM_DESTROY:
        {
            quit = true;
        }
        break;

        case WM_PAINT:
        {
            static PAINTSTRUCT paint;
            static HDC device_context;
            device_context = BeginPaint(window_handle, &paint);
            BitBlt(device_context,
                paint.rcPaint.left, paint.rcPaint.top,
                paint.rcPaint.right - paint.rcPaint.left, paint.rcPaint.bottom - paint.rcPaint.top,
                frame_device_context,
                paint.rcPaint.left, paint.rcPaint.top,
                SRCCOPY);
            EndPaint(window_handle, &paint);
        }
        break;

        case WM_SIZE:
        {
            frame_bitmap_info.bmiHeader.biWidth = LOWORD(lParam);
            frame_bitmap_info.bmiHeader.biHeight = HIWORD(lParam);

            if (frame_bitmap)
            {
                DeleteObject(frame_bitmap);
            }

            frame_bitmap = CreateDIBSection(NULL, &frame_bitmap_info, DIB_RGB_COLORS, (void**)&frame.pixels, 0, 0);
            SelectObject(frame_device_context, frame_bitmap);

            frame.width = LOWORD(lParam);
            frame.height = HIWORD(lParam);
        }
        break;

        case WM_KILLFOCUS:
        {
            has_focus = false;
            memset(keyboard, 0, 256 * sizeof(keyboard[0]));
        }
        break;

        case WM_SETFOCUS: has_focus = true; break;

        case WM_SYSKEYDOWN:
        case WM_SYSKEYUP:
        case WM_KEYDOWN:
        case WM_KEYUP:
        {
            if (has_focus)
            {
                static bool key_is_down, key_was_down;

                key_is_down = ((lParam & (1 << 31)) == 0);
                key_was_down = ((lParam & (1 << 30)) != 0);

                if (key_is_down != key_was_down)
                {
                    keyboard[(uint8_t)wParam] = key_is_down;
                }
            }
        }
        break;

        default:
        {
            return DefWindowProc(window_handle, message, wParam, lParam);
        }
    }

    return 0;
}