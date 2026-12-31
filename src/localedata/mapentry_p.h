/*
    SPDX-FileCopyrightText: 2021 Volker Krause <vkrause@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef MAPENTRY_P_H
#define MAPENTRY_P_H

#include <algorithm>
#include <cstdint>
#include <iterator>

#pragma pack(push)
#pragma pack(1)

template<typename KeyType>
struct MapEntry {
    KeyType m_key;
    uint16_t value;

    constexpr MapEntry(KeyType key, uint16_t v)
        : m_key(key)
        , value(v)
    {
    }

    constexpr KeyType key() const
    {
        return m_key;
    }
};

// unaligned 32bit reads are undefined behavior on some platform, so handle this manually
template<>
struct MapEntry<uint32_t> {
    uint16_t m_keyUp;
    uint16_t m_keyLow;
    uint16_t value;

    constexpr MapEntry(uint32_t key, uint16_t v)
        : m_keyUp((key >> 16) & 0xffff)
        , m_keyLow(key & 0xffff)
        , value(v)
    {
    }

    constexpr uint32_t key() const
    {
        return m_keyUp << 16 | m_keyLow;
    }
};

template<typename KeyType>
constexpr inline bool operator<(MapEntry<KeyType> lhs, MapEntry<KeyType> rhs)
{
    return lhs.key() < rhs.key();
}

template<typename KeyType>
constexpr inline bool operator<(MapEntry<KeyType> lhs, KeyType rhs)
{
    return lhs.key() < rhs;
}

template<typename KeyType>
constexpr inline bool operator<(KeyType lhs, MapEntry<KeyType> rhs)
{
    return lhs < rhs.key();
}

template<typename MapEntry, std::size_t N>
inline constexpr bool isSortedLookupTable(const MapEntry (&map)[N])
{
#if __cplusplus > 201703L && defined(__GNUC__) && __GNUC__ > 9 && !defined(__clang__)
    return std::is_sorted(std::begin(map), std::end(map));
#else
    (void)map;
    return true;
#endif
}

#pragma pack(pop)

#endif
