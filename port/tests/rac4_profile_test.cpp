// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2026 the OpenRAC contributors
//
// Deadlocked (NTSC-U) profile (game/rac4-ntsc/profile.cpp): reads mobys both from EE RAM and from
// captured 256-byte records copied onto the guest stack in kGuestPort (multi-moby render-to-texture
// passes such as the Arena Jumbotron in func_L00_005ADE50).
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>

#include "game/common/profile.h"
#include "tests/check.h"

extern "C" int rac4_loading_active(void) {
    return 0;
}

extern "C" int openrac_guest_overlay(void) {
    return 1;
}

extern "C" std::uint32_t openrac_relocate_level_data(int /*from*/, std::uint32_t address) {
    return address;
}

namespace {
using namespace openrac;

constexpr std::uint32_t kGuestPort = 0xE0000000u;

template <typename T>
void put_at(std::uint8_t* dst, std::uint32_t offset, T value) {
    std::memcpy(dst + offset, &value, sizeof(value));
}

std::array<std::uint8_t, 0x100> make_moby_record(
    std::int16_t oclass, float x, float y, float z, float scale, std::int16_t bangles = 0
) {
    std::array<std::uint8_t, 0x100> rec{};
    put_at<float>(rec.data(), 0x00u, x * 1024.0f);
    put_at<float>(rec.data(), 0x04u, y * 1024.0f);
    put_at<float>(rec.data(), 0x08u, z * 1024.0f);
    put_at<float>(rec.data(), 0x0Cu, 2.0f * 1024.0f);
    put_at<float>(rec.data(), 0x10u, x);
    put_at<float>(rec.data(), 0x14u, y);
    put_at<float>(rec.data(), 0x18u, z);
    rec[0x20u] = 1;
    put_at<std::uint16_t>(rec.data(), 0x2Eu, 0x1234u);
    put_at<float>(rec.data(), 0x70u, scale);
    put_at<std::int16_t>(rec.data(), 0x74u, bangles);
    put_at<std::int16_t>(rec.data(), 0xBCu, oclass);
    put_at<float>(rec.data(), 0xC0u, 1.0f);
    put_at<float>(rec.data(), 0xD4u, 1.0f);
    put_at<float>(rec.data(), 0xE8u, 1.0f);
    return rec;
}

void reads_stack_copied_moby_record_in_guest_port() {
    const host::GameProfile& profile = host::game_profile("rac4-ntsc");
    std::vector<std::uint8_t> ram(0x00400000u, 0);

    // A stack-allocated moby copy in kGuestPort (e.g. Vox class 8510 at 0xE00FFA20).
    constexpr std::uint32_t kStackMoby = kGuestPort + 0x000FFA20u;
    const auto rec = make_moby_record(8510, 1.5f, -2.0f, 3.25f, 0.5f, 0x0005);

    // Direct RAM lookup cannot read kGuestPort addresses.
    CHECK(!profile.read_moby(ram, kStackMoby).has_value());

    std::vector<host::LiveMoby> mobys;
    profile.add_moby_record(ram, kStackMoby, rec, mobys);

    // Base mesh + bangle 0 + bangle 2.
    CHECK(mobys.size() == 3u);
    if (mobys.size() == 3u) {
        CHECK(mobys[0].address == kStackMoby);
        CHECK(mobys[0].class_id == 8510);
        CHECK(mobys[0].model_class == -1);
        CHECK(!mobys[0].model_only);
        CHECK(mobys[0].occlusion == 0x1234u);
        CHECK(mobys[0].matrix[0] == 0.5f);
        CHECK(mobys[0].matrix[5] == 0.5f);
        CHECK(mobys[0].matrix[10] == 0.5f);
        CHECK(mobys[0].matrix[12] == 1.5f);
        CHECK(mobys[0].matrix[13] == -2.0f);
        CHECK(mobys[0].matrix[14] == 3.25f);
        CHECK(mobys[0].world_sphere == (std::array<float, 4>{1.5f, -2.0f, 3.25f, 2.0f}));

        CHECK(mobys[1].address == kStackMoby);
        CHECK(mobys[1].model_only);
        CHECK(mobys[1].model_class == 100000 + 8510 * 16 + 0);
        CHECK(mobys[2].model_only);
        CHECK(mobys[2].model_class == 100000 + 8510 * 16 + 2);
    }
}

void resolves_ram_tables_for_stack_record_and_matches_ram_moby() {
    const host::GameProfile& profile = host::game_profile("rac4-ntsc");
    std::vector<std::uint8_t> ram(0x00400000u, 0);

    // Armour slot 0 in EE RAM maps player class 9207 to armour look 3 (class 6003).
    constexpr std::uint32_t kArmorBuffer = 0x00300000u;
    put_at<std::int32_t>(ram.data(), 0x001DFC60u, 3);
    put_at<std::uint32_t>(ram.data(), 0x001DFC64u, kArmorBuffer);

    auto rec = make_moby_record(9207, 4.0f, 5.0f, 6.0f, 1.0f);
    put_at<std::uint32_t>(rec.data(), 0x24u, kArmorBuffer);

    constexpr std::uint32_t kStackMoby = kGuestPort + 0x000FFB20u;
    std::vector<host::LiveMoby> from_stack;
    profile.add_moby_record(ram, kStackMoby, rec, from_stack);
    CHECK(from_stack.size() == 1u);
    if (from_stack.size() == 1u) {
        CHECK(from_stack[0].address == kStackMoby);
        CHECK(from_stack[0].class_id == 9207);
        CHECK(from_stack[0].model_class == 6003);
    }

    // Same record placed in EE RAM produces the same result via add_moby.
    constexpr std::uint32_t kRamMoby = 0x00280000u;
    std::memcpy(ram.data() + kRamMoby, rec.data(), rec.size());
    std::vector<host::LiveMoby> from_ram;
    profile.add_moby(ram, kRamMoby, from_ram);
    CHECK(from_ram.size() == 1u);
    if (from_ram.size() == 1u && from_stack.size() == 1u) {
        CHECK(from_ram[0].address == kRamMoby);
        CHECK(from_ram[0].class_id == from_stack[0].class_id);
        CHECK(from_ram[0].model_class == from_stack[0].model_class);
        CHECK(from_ram[0].matrix == from_stack[0].matrix);
    }
}

}  // namespace

int main() {
    reads_stack_copied_moby_record_in_guest_port();
    resolves_ram_tables_for_stack_record_and_matches_ram_moby();
    return openrac::test::result();
}
