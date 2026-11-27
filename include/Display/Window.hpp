#pragma once
#include "Display/Display.hpp"
#include "Math/rect_2d.h"


struct Window
{
    DisableCopy(Window);
    DisableMove(Window);

    Mem::Allocator& allocator;
    Core::Opaque* impl;

    Window(Mem::Allocator& allocator, Core::Opaque* user_data, Display::HandleEventFn handle_event);
    ~Window();

    void enable_cpu_raster();
    void cpu_present(MemoryAddress pixels, const Rect2DI& dest, const Rect2DI& source);

    void poll();
    
    Vector2I get_size() const;
    void set_size(const Vector2I& new_size);
    MemoryAddress get_native_handle() const;
    GPU::SurfaceID get_surface() const;

    bool get_resizable() const;
    void set_resizable(bool resizable);
};
