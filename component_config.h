#pragma once
using ComponentProgress = void (*)(unsigned);
void component_init();
bool component_supported();
bool component_enabled();
const char *component_path();
bool component_set(const char *path, bool on, ComponentProgress progress = nullptr);
const char *component_status();
bool component_toggle(ComponentProgress progress = nullptr);
