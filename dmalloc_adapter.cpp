// Этот файл нужен только для отдельной сборки с dmalloc.
// Основной исходник inc/rbt.cpp не меняется.

#include <cstddef>
#include <new>

#define DMALLOC_DISABLE
#include <dmalloc.h>

// Перехватываю обычный new и передаю выделение памяти в dmalloc.
void* operator new(std::size_t size) {
    void* memory = dmalloc_malloc(
        __FILE__, __LINE__, size, DMALLOC_FUNC_NEW, 0, 0);
    if (memory == nullptr)
        throw std::bad_alloc();
    return memory;
}

// Для массивов нужен отдельный вариант new[].
void* operator new[](std::size_t size) {
    void* memory = dmalloc_malloc(
        __FILE__, __LINE__, size, DMALLOC_FUNC_NEW_ARRAY, 0, 0);
    if (memory == nullptr)
        throw std::bad_alloc();
    return memory;
}

// Освобождаю память через dmalloc вместо обычного delete.
void operator delete(void* memory) noexcept {
    if (memory != nullptr)
        dmalloc_free(__FILE__, __LINE__, memory,
                     DMALLOC_FUNC_DELETE);
}

void operator delete[](void* memory) noexcept {
    if (memory != nullptr)
        dmalloc_free(__FILE__, __LINE__, memory,
                     DMALLOC_FUNC_DELETE_ARRAY);
}
