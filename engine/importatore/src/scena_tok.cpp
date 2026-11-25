#include "scena_tok.hpp"

#include <array>

namespace m688::importatore::scena {

namespace {

struct Voce { int op; Opcode o; };
constexpr Voce TABELLA[] = {
    {0x00, {"END", ""}}, {0x01, {"CALL", "L"}}, {0x02, {"POS", "ww"}}, {0x03, {"DEPTH_NOW", "w"}}, {0x04, {"TYPE", "b"}},
    {0x05, {"FLAGS", "b"}}, {0x06, {"HEAD_NOW", "w"}}, {0x07, {"SPEED_NOW", "w"}}, {0x08, {"P_DIVE", "w"}},
    {0x09, {"P_TURN", "w"}}, {0x0a, {"P_ACCEL", "w"}}, {0x0b, {"P_VMAX", "w"}}, {0x0c, {"P_3A", "b"}}, {0x0d, {"P_3B", "b"}},
    {0x0e, {"P_3C", "b"}}, {0x0f, {"P_SKILL", "b"}}, {0x10, {"NEW_UNIT", ""}}, {0x11, {"CLEAR", ""}},
    {0x12, {"GOTO_XY", "wwwL"}}, {0x13, {"P_4C", "b"}}, {0x14, {"AT", "TL"}}, {0x15, {"STORE", ""}},
    {0x16, {"SELECT_CUR", ""}}, {0x17, {"SET_24", "w"}}, {0x18, {"SET_2A", "w"}}, {0x19, {"TURN_TO", "w"}},
    {0x1a, {"SPEED_STEP", "wb"}}, {0x1b, {"LOAD", ""}}, {0x1c, {"PURSUE", "wLL"}}, {0x1d, {"PURSUE2", "wLL"}},
    {0x1e, {"BEHAVIOR", "L"}}, {0x1f, {"HANDLERS_A", "HHHHHH"}}, {0x20, {"TURN_RATE", "w"}}, {0x21, {"TELEGRAPH", "w"}},
    {0x22, {"DEPTH_TO", "ww"}}, {0x23, {"MSG_IF_PLAYER", "b"}}, {0x24, {"HEAD_TO", "w"}}, {0x25, {"HANDLERS_B", "HHHHHHH"}},
    {0x26, {"HANDLERS_C", "HHHHHH"}}, {0x27, {"STOP_NAV", ""}}, {0x28, {"UNIT_TYPE", "b"}}, {0x29, {"P_3C2", "b"}},
    {0x2a, {"PING", ""}}, {0x2b, {"CANCEL", "L"}}, {0x2c, {"CANCEL_ALL", ""}}, {0x2d, {"LAUNCH", "LL"}}, {0x2e, {"BREAK", ""}},
    {0x2f, {"F54_2", "b"}}, {0x30, {"F54_1", "b"}}, {0x31, {"HANDLERS_D", "HHHHHH"}}, {0x32, {"NO_BEHAVIOR", ""}},
    {0x33, {"LINK", "b"}}, {0x34, {"SAVE_TARGET", ""}}, {0x35, {"DEPTH_MAX", "w"}}, {0x36, {"TARGET_ID", "w"}},
    {0x37, {"SELECT_LAST", ""}}, {0x38, {"HEALTH", "b"}}, {0x39, {"NAVFLAG", "b"}}, {0x3a, {"LAYERS", "www"}},
    {0x3b, {"ENGAGE", "bLL"}}, {0x3c, {"IF_TRACK_LONG", "L"}}, {0x3d, {"IF_TRACK_GOOD", "L"}}, {0x3e, {"IF_TGT_F20", "L"}},
    {0x3f, {"IF_TGT_ENEMY", "L"}}, {0x40, {"IF_TGT_F02", "L"}}, {0x41, {"IF_TGT_NEUTRAL", "L"}}, {0x42, {"IF_TRACK_MED", "L"}},
    {0x43, {"GOTO", "L"}}, {0x44, {"IF_RND", "bL"}}, {0x45, {"IF_ID", "wL"}}, {0x46, {"UFLAGS", "b"}}, {0x47, {"IF_UFLAGS", "bL"}},
    {0x48, {"IF_EXISTS", "wL"}}, {0x49, {"UFLAGS_INC", ""}}, {0x4a, {"IF_ID2", "wL"}}, {0x4b, {"IF_TGT_ID", "wL"}},
    {0x4c, {"VAR_SET", "Vw"}}, {0x4d, {"VAR_INC", "V"}}, {0x4e, {"IF_VAR_GT", "VwL"}}, {0x4f, {"IF_VAR_LT", "VwL"}},
    {0x50, {"IF_VAR_EQ", "VwL"}}, {0x51, {"VAR_DEC", "V"}}, {0x52, {"IF_HIT", "wL"}}, {0x53, {"IF_TGT_NEAR", "wL"}},
    {0x54, {"ATTACK", "ub"}}, {0x55, {"MSG", "b"}}, {0x56, {"IF_TGT_LOCKED", "L"}}, {0x57, {"CONTACTS_MARK", ""}},
    {0x58, {"HANDLERS_E", "HHH"}}, {0x59, {"SELECT_TGT", ""}}, {0x5a, {"MISSILE", ""}}, {0x5b, {"RETARGET", ""}},
    {0x5c, {"F54_4", "b"}}, {0x5d, {"IF_IN_RECT", "wwwwL"}}, {0x5e, {"IF_TGT_F03", "L"}}, {0x5f, {"UFLAGS_DEC", ""}},
    {0x60, {"RANDOM", ""}}, {0x61, {"TURN_TO_TGT", ""}}, {0x62, {"NAV_ON", ""}}, {0x63, {"TURN_REL", "w"}},
    {0x64, {"GOTO_TGT", "wL"}}, {0x65, {"IF_VARCMP", "VVLL"}}, {0x66, {"MATCH_DEPTH", ""}}, {0x67, {"MATCH_SPEED", ""}},
    {0x68, {"IF_PLAYER1", "L"}}, {0x69, {"IF_STANDARD", "L"}}, {0x6a, {"ATTACK_RND", "b"}}, {0x6b, {"SELECT_LINKED", ""}},
    {0x6c, {"IF_X_GT", "wL"}}, {0x6d, {"IF_UFLAG_BIT", "Lb"}}, {0x6e, {"UFLAG_SET", "b"}}, {0x6f, {"UFLAG_CLR", "b"}},
    {0x70, {"CLR_2C", ""}}, {0x71, {"TURN_AWAY", ""}}, {0x72, {"JUMP_TO_TGT", ""}}, {0x73, {"TRANSIENT", ""}},
    {0x74, {"SELECT_ID", "w"}}, {0x75, {"IF_TAMPERED", "L"}}, {0x76, {"HANDLERS_F", "HH"}},
};

const std::array<const Opcode*, 256>& indice() {
    static const std::array<const Opcode*, 256> t = [] {
        std::array<const Opcode*, 256> a{};
        for (const auto& v : TABELLA) a[static_cast<std::size_t>(v.op)] = &v.o;
        return a;
    }();
    return t;
}

}  // namespace

const Opcode* opcode(int op) { return op >= 0 && op < 256 ? indice()[static_cast<std::size_t>(op)] : nullptr; }

std::optional<Istruzione> decodifica(const std::vector<std::uint8_t>& d, int pos) {
    if (pos < 0 || static_cast<std::size_t>(pos) >= d.size()) return std::nullopt;   // d[pos] in Python solleverebbe
    const Opcode* o = opcode(d[static_cast<std::size_t>(pos)]);
    if (!o) return std::nullopt;
    Istruzione i;
    i.op = d[static_cast<std::size_t>(pos)];
    i.nome = o->nome;
    std::size_t p = static_cast<std::size_t>(pos) + 1;
    for (const char* c = o->spec; *c; ++c) {
        const std::size_t n = *c == 'b' ? 1 : 2;
        if (p + n > d.size()) return std::nullopt;
        int v;
        if (*c == 'b') {
            v = d[p];
        } else {
            v = d[p] | (d[p + 1] << 8);
            if (*c == 'w' && v >= 0x8000) v -= 0x10000;
        }
        i.arg.push_back({*c, v});
        p += n;
    }
    i.prossima = static_cast<int>(p);
    return i;
}

}  // namespace m688::importatore::scena
