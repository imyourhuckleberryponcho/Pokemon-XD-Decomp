# Commands of the battle scripts (fightSeqWaza.s, fightSeqItem.s).
# Each command is one byte, the index into WazaSequenceTbl (fightSeqWSWaza.cpp), followed by its operands without padding.
# The macro names are the names of the C functions that run them; the operand names follow the Ws...Cmd structs there.

# An address USERWORK+n means offset n in the interpreter's UserWork (wsResolve, fightSeqBasis.cpp).
.set USERWORK, 0xFF000000

.macro WS_BADGECHECK
	.byte 0x00
.endm

.macro WS_HITCHECK jump, arg
	.byte 0x01
	.4byte \jump
	.2byte \arg
.endm

.macro WS_ATTACK_MESSAGE
	.byte 0x02
.endm

.macro WS_ATTACK_MESSAGE2
	.byte 0x03
.endm

.macro WS_PP_DEC
	.byte 0x04
.endm

.macro WS_CRITICAL_CHECK
	.byte 0x05
.endm

.macro WS_DAMAGE_CALC
	.byte 0x06
.endm

.macro WS_TYPE_CHECK
	.byte 0x07
.endm

.macro WS_DAMAGE_LOSS
	.byte 0x08
.endm

.macro WS_DAMAGE_LOSS_ONLY
	.byte 0x09
.endm

.macro WS_WAZA_EFFECT
	.byte 0x0A
.endm

.macro WS_EFFECT_WAIT side
	.byte 0x0B
	.byte \side
.endm

.macro WS_HP_DEC side
	.byte 0x0C
	.byte \side
.endm

.macro WS_HP_DEC_WAIT side
	.byte 0x0D
	.byte \side
.endm

.macro WS_CRITICAL_MESSAGE
	.byte 0x0E
.endm

.macro WS_WAZAKOUKA_SE
	.byte 0x0F
.endm

.macro WS_WAZAKOUKA_MESSAGE
	.byte 0x10
.endm

.macro WS_MESSAGE arg
	.byte 0x11
	.4byte \arg
.endm

.macro WS_ALERT_MESSAGE arg
	.byte 0x12
	.2byte \arg
.endm

.macro WS_MESSAGE_WAIT arg
	.byte 0x13
	.2byte \arg
.endm

.macro WS_MESSAGE_TBL arg
	.byte 0x14
	.4byte \arg
.endm

.macro WS_ALERT_MESSAGE_TBL arg
	.byte 0x15
	.4byte \arg
.endm

.macro WS_TSUIKA_CHECK
	.byte 0x16
.endm

.macro WS_TSUIKA_DIRECT_ACT
	.byte 0x17
.endm

.macro WS_TSUIKA_INDIRECT_ACT
	.byte 0x18
.endm

.macro WS_SAKUJO side
	.byte 0x19
	.byte \side
.endm

.macro WS_KIZETSU_CHECK side, arg, jump
	.byte 0x1A
	.byte \side
	.byte \arg
	.4byte \jump
.endm

.macro WS_KIZETSU side
	.byte 0x1B
	.byte \side
.endm

.macro WS_KIZETSU_WAIT side
	.byte 0x1C
	.byte \side
.endm

.macro WS_CONDITION_CHECK side, kind, jump
	.byte 0x1D
	.byte \side
	.4byte \kind
	.4byte \jump
.endm

.macro WS_CONDITION2_CHECK side, arg, jump
	.byte 0x1E
	.byte \side
	.4byte \arg
	.4byte \jump
.endm

.macro WS_SPEABI_CHECK side, tokusei, jump
	.byte 0x1F
	.byte \side
	.byte \tokusei
	.4byte \jump
.endm

.macro WS_SIDECONDITION_CHECK side, id, jump
	.byte 0x20
	.byte \side
	.2byte \id
	.4byte \jump
.endm

.macro WS_CONDCHG_CHECK side, kind, type, value, jump
	.byte 0x21
	.byte \side
	.byte \kind
	.byte \type
	.byte \value
	.4byte \jump
.endm

.macro WS_WAZAKOUKA_CHECK side, id, expect, jump
	.byte 0x22
	.byte \side
	.4byte \id
	.byte \expect
	.4byte \jump
.endm

.macro WS_CHECK_TYPE side, type, jump
	.byte 0x23
	.byte \side
	.byte \type
	.4byte \jump
.endm

.macro WS_GET_EXP side
	.byte 0x24
	.byte \side
.endm

.macro WS_ZENMETSU_CHECK flag
	.byte 0x25
	.4byte \flag
.endm

.macro WS_LOOP_INIT
	.byte 0x26
.endm

.macro WS_LOOPCNT side
	.byte 0x27
	.byte \side
.endm

.macro WS_LOOP jump
	.byte 0x28
	.4byte \jump
.endm

.macro WS_JUMP arg
	.byte 0x29
	.4byte \arg
.endm

.macro WS_IF8 kind, addr, value, jump
	.byte 0x2A
	.byte \kind
	.4byte \addr
	.byte \value
	.4byte \jump
.endm

.macro WS_IF16 kind, addr, value, jump
	.byte 0x2B
	.byte \kind
	.4byte \addr
	.2byte \value
	.4byte \jump
.endm

.macro WS_IF32 kind, addr, value, jump
	.byte 0x2C
	.byte \kind
	.4byte \addr
	.4byte \value
	.4byte \jump
.endm

.macro WS_IFWEQ a, b, count, jump
	.byte 0x2D
	.4byte \a
	.4byte \b
	.byte \count
	.4byte \jump
.endm

.macro WS_IFWNE a, b, count, jump
	.byte 0x2E
	.4byte \a
	.4byte \b
	.byte \count
	.4byte \jump
.endm

.macro WS_SETVALUE addr, value
	.byte 0x2F
	.4byte \addr
	.byte \value
.endm

.macro WS_ADDVALUE addr, value
	.byte 0x30
	.4byte \addr
	.byte \value
.endm

.macro WS_SUBVALUE addr, value
	.byte 0x31
	.4byte \addr
	.byte \value
.endm

.macro WS_SETWORK dst, src, count
	.byte 0x32
	.4byte \dst
	.4byte \src
	.byte \count
.endm

.macro WS_SETWORKOFS dst, table, ofs, count
	.byte 0x33
	.4byte \dst
	.4byte \table
	.4byte \ofs
	.byte \count
.endm

.macro WS_SET8BIT addr, value
	.byte 0x34
	.4byte \addr
	.byte \value
.endm

.macro WS_SET16BIT addr, value
	.byte 0x35
	.4byte \addr
	.2byte \value
.endm

.macro WS_SET32BIT addr, value
	.byte 0x36
	.4byte \addr
	.4byte \value
.endm

.macro WS_RESET8BIT addr, value
	.byte 0x37
	.4byte \addr
	.byte \value
.endm

.macro WS_RESET16BIT addr, value
	.byte 0x38
	.4byte \addr
	.2byte \value
.endm

.macro WS_RESET32BIT addr, value
	.byte 0x39
	.4byte \addr
	.4byte \value
.endm

.macro WS_WAIT arg
	.byte 0x3A
	.2byte \arg
.endm

.macro WS_CLIENT_BIT_WAIT
	.byte 0x3B
.endm

.macro WS_HP_GAUGE_REDRAW side
	.byte 0x3C
	.byte \side
.endm

.macro WS_SEQRET
	.byte 0x3D
.endm

.macro WS_WAZAEND
	.byte 0x3E
.endm

.macro WS_SEQEND
	.byte 0x3F
.endm

.macro WS_SPEABIEND
	.byte 0x40
.endm

.macro WS_GUARDCHECK jump
	.byte 0x41
	.4byte \jump
.endm

.macro WS_GOSUB arg
	.byte 0x42
	.4byte \arg
.endm

.macro WS_MONS_TYPE side, type, jump
	.byte 0x43
	.byte \side
	.byte \type
	.4byte \jump
.endm

.macro WS_SPEABI_HAVE_CHECK side, jump
	.byte 0x44
	.byte \side
	.4byte \jump
.endm

.macro WS_ALERTEND
	.byte 0x45
.endm

.macro WS_FIGHT_EFFECT side, effect, arg
	.byte 0x46
	.byte \side
	.byte \effect
	.4byte \arg
.endm

.macro WS_FIGHT_EFFECT2 side, effect, arg
	.byte 0x47
	.byte \side
	.4byte \effect
	.4byte \arg
.endm

.macro WS_COND_CHG_WORK_SET
	.byte 0x48
.endm

.macro WS_COND_CHG_BIT_CHECK side, arg
	.byte 0x49
	.byte \side
	.2byte \arg
.endm

.macro WS_WKC_ACT arg
	.byte 0x4A
	.2byte \arg
.endm

.macro WS_TYPE_CHECK_NO_HIT
	.byte 0x4B
.endm

.macro WS_MODOSU_EFFECT
	.byte 0x4C
.endm

.macro WS_APPEAR_EFFECT_INIT side
	.byte 0x4D
	.byte \side
.endm

.macro WS_APPEAR_EFFECT arg
	.byte 0x4E
	.2byte \arg
.endm

.macro WS_APPEAR_EFFECT_WAIT arg
	.byte 0x4F
	.2byte \arg
.endm

.macro WS_RESHUFFLE_CHECK side, jump, arg
	.byte 0x50
	.byte \side
	.4byte \jump
	.byte \arg
.endm

.macro WS_POKE_RESHUFFLE side, jump
	.byte 0x51
	.byte \side
	.4byte \jump
.endm

.macro WS_POKE_RESHUFFLE_WAIT arg
	.byte 0x52
	.2byte \arg
.endm

.macro WS_POKE_RESHUFFLE_END side
	.byte 0x53
	.byte \side
.endm

.macro WS_TRAINER_APPEAR side
	.byte 0x54
	.byte \side
.endm

.macro WS_SE_PLAY arg
	.byte 0x55
	.2byte \arg
.endm

.macro WS_ME_PLAY arg
	.byte 0x56
	.2byte \arg
.endm

.macro WS_VOICE side
	.byte 0x57
	.byte \side
.endm

.macro WS_END_FIGHT
	.byte 0x58
.endm

.macro WS_POKEDELACTOR side
	.byte 0x59
	.byte \side
.endm

.macro WS_WAZAOBOE_CHECK jump, jump2, arg
	.byte 0x5A
	.4byte \jump
	.4byte \jump2
	.byte \arg
.endm

.macro WS_WAZAWASURE_CHECK jump
	.byte 0x5B
	.4byte \jump
.endm

.macro WS_WAZAAKIRAME_CHECK jump
	.byte 0x5C
	.4byte \jump
.endm

.macro WS_POKE_BLINK side
	.byte 0x5D
	.byte \side
.endm

.macro WS_OKODUKAI_CALC jump
	.byte 0x5E
	.4byte \jump
.endm

.macro WS_WAZA_GET
	.byte 0x5F
.endm

.macro WS_SWITCH_A_D
	.byte 0x60
.endm

.macro WS_INC_RECORD side
	.byte 0x61
	.byte \side
.endm

.macro WS_BALL_GAUGE_SET side
	.byte 0x62
	.byte \side
.endm

.macro WS_BALL_GAUGE_OFF side
	.byte 0x63
	.byte \side
.endm

.macro WS_WAZASEQADRS side
	.byte 0x64
	.byte \side
.endm

.macro WS_STATUS_EFFECT side
	.byte 0x65
	.byte \side
.endm

.macro WS_STATUS_EFFECT2 side, arg
	.byte 0x66
	.byte \side
	.4byte \arg
.endm

.macro WS_STATUS_EFFECT_DIRECT side, arg, arg2
	.byte 0x67
	.byte \side
	.byte \arg
	.4byte \arg2
.endm

.macro WS_YES_NO_WINDOW
	.byte 0x68
.endm

.macro WS_SCA_END_SET
	.byte 0x69
.endm

.macro WS_KORAERU_CHECK
	.byte 0x6A
.endm

.macro WS_KILLITEM side
	.byte 0x6B
	.byte \side
.endm

.macro WS_RESHUFFLE_NICKNAME
	.byte 0x6C
.endm

.macro WS_STATUS_WINDOW
	.byte 0x6D
.endm

.macro WS_EXPFLAG_CLEAR
	.byte 0x6E
.endm

.macro WS_GET_RESHUFFLE_CLIENT
	.byte 0x6F
.endm

.macro WS_VANISH_OFF side
	.byte 0x70
	.byte \side
.endm

.macro WS_TOKUSYUNO_SET
	.byte 0x71
.endm

.macro WS_OBOEWAZANO_SET
	.byte 0x72
.endm

.macro WS_ESCAPE_CHECK jump
	.byte 0x73
	.4byte \jump
.endm

.macro WS_POKE_HPMAX_RATE side
	.byte 0x74
	.byte \side
.endm

.macro WS_POKE_HPDEC_RATE side
	.byte 0x75
	.byte \side
.endm

.macro WS_STATUS_RECOVER
	.byte 0x76
.endm

.macro WS_SUBROUTINE_CALL arg
	.byte 0x77
	.2byte \arg
.endm

.macro WS_TOKUSEI_SET side
	.byte 0x78
	.byte \side
.endm

.macro WS_GUARD_SUCCESS_CHECK
	.byte 0x79
.endm

.macro WS_JIBAKU_INIT side
	.byte 0x7A
	.byte \side
.endm

.macro WS_JIBAKU
	.byte 0x7B
.endm

.macro WS_JIBAKU_LOOP jump, arg
	.byte 0x7C
	.4byte \jump
	.byte \arg
.endm

.macro WS_KAIFUKU jump, arg
	.byte 0x7D
	.4byte \jump
	.byte \arg
.endm

.macro WS_OUMU_CHECK
	.byte 0x7E
.endm

.macro WS_REFLEC
	.byte 0x7F
.endm

.macro WS_YADORIGI
	.byte 0x80
.endm

.macro WS_DAMAGE_CHG side
	.byte 0x81
	.byte \side
.endm

.macro WS_NEMURU jump
	.byte 0x82
	.4byte \jump
.endm

.macro WS_NEKODAMASHI jump
	.byte 0x83
	.4byte \jump
.endm

.macro WS_SAWAGU
	.byte 0x84
.endm

.macro WS_SAWAGU_CHECK jump
	.byte 0x85
	.4byte \jump
.endm

.macro WS_TAKUWAERU
	.byte 0x86
.endm

.macro WS_HAKIDASU jump
	.byte 0x87
	.4byte \jump
.endm

.macro WS_NOMIKOMU jump
	.byte 0x88
	.4byte \jump
.endm

.macro WS_SUITORI
	.byte 0x89
.endm

.macro WS_CONDCHG side, jump
	.byte 0x8A
	.byte \side
	.4byte \jump
.endm

.macro WS_KUROIKIRI
	.byte 0x8B
.endm

.macro WS_GAMAN
	.byte 0x8C
.endm

.macro WS_ABARERU
	.byte 0x8D
.endm

.macro WS_RENZOKU side
	.byte 0x8E
	.byte \side
.endm

.macro WS_RENZOKU_NUM_INIT
	.byte 0x8F
.endm

.macro WS_HUKITOBASHI jump
	.byte 0x90
	.4byte \jump
.endm

.macro WS_TEXTURE jump
	.byte 0x91
	.4byte \jump
.endm

.macro WS_KOBAN_CHECK
	.byte 0x92
.endm

.macro WS_HIKARINOKABE
	.byte 0x93
.endm

.macro WS_ICHIGEKI jump
	.byte 0x94
	.4byte \jump
.endm

.macro WS_HPHALF
	.byte 0x95
.endm

.macro WS_WEATHER_CHANGE arg
	.byte 0x96
	.2byte \arg
.endm

.macro WS_WEATHER_KEEP
	.byte 0x97
.endm

.macro WS_MEROMERO jump
	.byte 0x98
	.4byte \jump
.endm

.macro WS_CONDITION_GAUGE side
	.byte 0x99
	.byte \side
.endm

.macro WS_SHIROIKIRI
	.byte 0x9A
.endm

.macro WS_KIAIDAME
	.byte 0x9B
.endm

.macro WS_HENSHIN
	.byte 0x9C
.endm

.macro WS_MIGAWARI
	.byte 0x9D
.endm

.macro WS_MONOMANE jump
	.byte 0x9E
	.4byte \jump
.endm

.macro WS_YUBIWOHURU
	.byte 0x9F
.endm

.macro WS_CHIKYUUNAGE
	.byte 0xA0
.endm

.macro WS_PSYCHOWAVE
	.byte 0xA1
.endm

.macro WS_COUNTER jump
	.byte 0xA2
	.4byte \jump
.endm

.macro WS_MIRRORCOAT jump
	.byte 0xA3
	.4byte \jump
.endm

.macro WS_KANASHIBARI jump
	.byte 0xA4
	.4byte \jump
.endm

.macro WS_ENCORE jump
	.byte 0xA5
	.4byte \jump
.endm

.macro WS_ITAMIWAKE jump
	.byte 0xA6
	.4byte \jump
.endm

.macro WS_TEXTURE2 jump
	.byte 0xA7
	.4byte \jump
.endm

.macro WS_LOCKON
	.byte 0xA8
.endm

.macro WS_SKETCH jump
	.byte 0xA9
	.4byte \jump
.endm

.macro WS_NEGOTO jump
	.byte 0xAA
	.4byte \jump
.endm

.macro WS_MICHIDURE jump
	.byte 0xAB
	.4byte \jump
.endm

.macro WS_MICHIDURE_CHECK
	.byte 0xAC
.endm

.macro WS_JITABATA
	.byte 0xAD
.endm

.macro WS_URAMI jump
	.byte 0xAE
	.4byte \jump
.endm

.macro WS_IYASHINOSUZU
	.byte 0xAF
.endm

.macro WS_NOROI jump
	.byte 0xB0
	.4byte \jump
.endm

.macro WS_MAKIBISHI jump
	.byte 0xB1
	.4byte \jump
.endm

.macro WS_MIYABURU
	.byte 0xB2
.endm

.macro WS_HOROBINOUTA jump
	.byte 0xB3
	.4byte \jump
.endm

.macro WS_KOROGARU
	.byte 0xB4
.endm

.macro WS_IBARU side, jump
	.byte 0xB5
	.byte \side
	.4byte \jump
.endm

.macro WS_RENZOKUGIRI
	.byte 0xB6
.endm

.macro WS_NATSUKI
	.byte 0xB7
.endm

.macro WS_PRESENT
	.byte 0xB8
.endm

.macro WS_SHINPINOMAMORI
	.byte 0xB9
.endm

.macro WS_MAGNITUDE
	.byte 0xBA
.endm

.macro WS_OIUCHI_CHECK jump
	.byte 0xBB
	.4byte \jump
.endm

.macro WS_HARADAIKO jump
	.byte 0xBC
	.4byte \jump
.endm

.macro WS_JIKOANJI jump
	.byte 0xBD
	.4byte \jump
.endm

.macro WS_KOUSOKUSPIN
	.byte 0xBE
.endm

.macro WS_MARUKUNARU
	.byte 0xBF
.endm

.macro WS_WEATHERKAIFUKU jump
	.byte 0xC0
	.4byte \jump
.endm

.macro WS_MEZAMERUPOWER
	.byte 0xC1
.endm

.macro WS_JISIN
	.byte 0xC2
.endm

.macro WS_MIRAIYOCHI jump
	.byte 0xC3
	.4byte \jump
.endm

.macro WS_HUKURODATAKI jump, jump2
	.byte 0xC4
	.4byte \jump
	.4byte \jump2
.endm

.macro WS_KIERUTAME
	.byte 0xC5
.endm

.macro WS_KIERUTAME_AFTAR
	.byte 0xC6
.endm

.macro WS_CHIISAKUNARU
	.byte 0xC7
.endm

.macro WS_OKIMIYAGE jump
	.byte 0xC8
	.4byte \jump
.endm

.macro WS_KONOYUBITOMARE
	.byte 0xC9
.endm

.macro WS_JUUDEN
	.byte 0xCA
.endm

.macro WS_SHIZENNOCHIKARA
	.byte 0xCB
.endm

.macro WS_REFLESH jump
	.byte 0xCC
	.4byte \jump
.endm

.macro WS_ICHAMON jump
	.byte 0xCD
	.4byte \jump
.endm

.macro WS_KIAIPUNCH jump
	.byte 0xCE
	.4byte \jump
.endm

.macro WS_CHOUHATSU jump
	.byte 0xCF
	.4byte \jump
.endm

.macro WS_TEDASUKE jump
	.byte 0xD0
	.4byte \jump
.endm

.macro WS_TRICK jump
	.byte 0xD1
	.4byte \jump
.endm

.macro WS_NARIKIRI jump
	.byte 0xD2
	.4byte \jump
.endm

.macro WS_NEGAIGOTO side, jump
	.byte 0xD3
	.byte \side
	.4byte \jump
.endm

.macro WS_NEWOHARU jump
	.byte 0xD4
	.4byte \jump
.endm

.macro WS_REVENGE
	.byte 0xD5
.endm

.macro WS_AKUBI jump
	.byte 0xD6
	.4byte \jump
.endm

.macro WS_GAMUSYARA jump
	.byte 0xD7
	.4byte \jump
.endm

.macro WS_HUNKA
	.byte 0xD8
.endm

.macro WS_SKILLSWAP jump
	.byte 0xD9
	.4byte \jump
.endm

.macro WS_HUUIN jump
	.byte 0xDA
	.4byte \jump
.endm

.macro WS_ONNEN jump
	.byte 0xDB
	.4byte \jump
.endm

.macro WS_KETAGURI
	.byte 0xDC
.endm

.macro WS_NEKONOTE jump
	.byte 0xDD
	.4byte \jump
.endm

.macro WS_MAGICCORT jump
	.byte 0xDE
	.4byte \jump
.endm

.macro WS_YOKODORI jump
	.byte 0xDF
	.4byte \jump
.endm

.macro WS_IKAKU jump
	.byte 0xE0
	.4byte \jump
.endm

.macro WS_SIZENKAIHUKU side
	.byte 0xE1
	.byte \side
.endm

.macro WS_HP_CHECK side, jump
	.byte 0xE2
	.byte \side
	.4byte \jump
.endm

.macro WS_HIMITUNOTIKARA
	.byte 0xE3
.endm

.macro WS_MONOHIROI
	.byte 0xE4
.endm

.macro WS_TENKIYA
	.byte 0xE5
.endm

.macro WS_TENKIYA_CHECK
	.byte 0xE6
.endm

.macro WS_ASOBI jump
	.byte 0xE7
	.4byte \jump
.endm

.macro WS_WEATHER_BALL
	.byte 0xE8
.endm

.macro WS_RECYCLE jump
	.byte 0xE9
	.4byte \jump
.endm

.macro WS_HOGOSYOKU jump
	.byte 0xEA
	.4byte \jump
.endm

.macro WS_HUKITOBASHI_OIUCHI jump
	.byte 0xEB
	.4byte \jump
.endm

.macro WS_YOKODORI_CLIENT_SET
	.byte 0xEC
.endm

.macro WS_KAWARAWARI
	.byte 0xED
.endm

.macro WS_DARKREMOVE
	.byte 0xEE
.endm

.macro WS_TELEPORT jump
	.byte 0xEF
	.4byte \jump
.endm

.macro WS_BALL_THROW
	.byte 0xF0
.endm

.macro WS_ADD_POKE jump
	.byte 0xF1
	.4byte \jump
.endm

.macro WS_ZUKAN_CHECK jump
	.byte 0xF2
	.4byte \jump
.endm

.macro WS_ZUKAN
	.byte 0xF3
.endm

.macro WS_NICKNAME jump
	.byte 0xF4
	.4byte \jump
.endm

.macro WS_ITEM_HP_KAIFUKU
	.byte 0xF5
.endm

.macro WS_ITEM_CONDITION_RECOVER
	.byte 0xF6
.endm

.macro WS_ITEMEND
	.byte 0xF7
.endm

.macro WS_GETEND
	.byte 0xF8
.endm

.macro WS_STATUS_GET8 side, kind, index, id, sub, value
	.byte 0xF9
	.byte \side
	.4byte \kind
	.4byte \index
	.2byte \id
	.4byte \sub
	.4byte \value
.endm

.macro WS_STATUS_GET16 side, kind, index, id, sub, value
	.byte 0xFA
	.byte \side
	.4byte \kind
	.4byte \index
	.2byte \id
	.4byte \sub
	.4byte \value
.endm

.macro WS_STATUS_GET32 side, kind, index, id, sub, value
	.byte 0xFB
	.byte \side
	.4byte \kind
	.4byte \index
	.2byte \id
	.4byte \sub
	.4byte \value
.endm

.macro WS_STATUS_SET8 side, kind, index, id, sub, value
	.byte 0xFC
	.byte \side
	.4byte \kind
	.4byte \index
	.2byte \id
	.4byte \sub
	.4byte \value
.endm

.macro WS_STATUS_SET16 side, kind, index, id, sub, value
	.byte 0xFD
	.byte \side
	.4byte \kind
	.4byte \index
	.2byte \id
	.4byte \sub
	.4byte \value
.endm

.macro WS_STATUS_SET32 side, kind, index, id, sub, value
	.byte 0xFE
	.byte \side
	.4byte \kind
	.4byte \index
	.2byte \id
	.4byte \sub
	.4byte \value
.endm
