---
address: 0x001003BC
tags: [function, weather, heap, init]
status: partial
---
# `Weather_InitWeatherHeap` (0x001003BC)

## 1. Overview
- **Subsystem:** Weather
- **Role:** Allocates the WeatherHeap block (30,208 bytes / `0x7600`) via a 3-part heap API and stores the resulting pointer in the global `DAT_00951c44`.
- **Address:** `0x001003BC`
- **Status:** `partial` — heap API functions (`FUN_002F6E48/5C/70`) not yet fully documented; callers not traced.

---

## 2. Arguments

| | Type | Notes |
|---|---|---|
| `param_1` | `undefined4` | Passed to allocator as 3rd arg — likely parent allocator or arena handle |

## 3. Returns

`DAT_00951c44` — pointer to the newly allocated WeatherHeap block (also stored in the global directly).

## 4. Decompiled Implementation (Ghidra 12.1.3 — fresh run 2026-10-19)

```c
undefined4 Weather_InitWeatherHeap(undefined4 param_1)
{
  undefined4 uVar1;
  undefined1 auStack_18[12];

  uVar1 = FUN_002f6e48(auStack_18, "WeatherHeap"); // init heap descriptor on stack
  DAT_00951c44 = FUN_002f6e5c(0x7600, uVar1, param_1, 1, 0); // allocate 30208 bytes
  FUN_002f6e70(auStack_18);                          // release stack descriptor
  return DAT_00951c44;
}
```

> [!WARNING]
> Предыдущая версия статьи (2026-03-21) содержала **неверный псевдокод** с `DAT_001003FC + 0x10` и дополнительными строками записи/возврата, которых не существует в реальном декомпиле. Обнаружено в аудите 2026-10-19 и исправлено.

## 5. Heap API pattern

| Адрес | Роль |
|-------|------|
| `FUN_002F6E48` | Init heap descriptor (stack-local) |
| `FUN_002F6E5C` | Allocate block (`size, desc, allocator, flag, flag`) |
| `FUN_002F6E70` | Release stack descriptor |

## 6. Open Questions

- `FUN_002F6E48/5C/70` — полный хип-API не задокументирован. Требует отдельного исследования.
- Кто вызывает `Weather_InitWeatherHeap`? Xrefs не трассированы.

## See also

[[weather]] — system overview
