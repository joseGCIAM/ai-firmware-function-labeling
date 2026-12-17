/*
 * ctl.c  --  CONTROL SET skeleton (41 functions). Fill every ____ yourself.
 *
 * RULES (these keep the experiment valid)
 *  1. Write the constants and log wording YOURSELF. Do not copy them from any
 *     library, textbook, or from me. Random constants: see the plan, step 3.
 *  2. Log strings: plain words about the event. NEVER put the function name,
 *     __func__, __FILE__, or assert() in them.
 *  3. Keep the function names and the NOIPA attribute exactly as written.
 *     Names are the answer key. Do not add, remove, or reorder functions.
 *  4. No libc, no 64-bit division/modulo, no floats, no big struct copies.
 *  5. This file never goes into the labeling folder. Only ctl.bin does.
 *
 * Style: explicit types, no var, basic for/while loops, early returns.
 * Entry (ctl_main) must stay FIRST in the file so it lands at offset 0.
 */
#include <stdint.h>
#include <stddef.h>

#define NOIPA __attribute__((noipa))

#define PC_MAGIC     0x4C435250u   /* bytes 'P' 'R' 'C' 'L' little endian; keep */
#define PC_HDR_SIZE  24u
#define PC_ENT_SIZE  12u

enum {
    PC_OK      = 0,
    PC_E_SHORT = 0x101,
    PC_E_MAGIC = 0x102,
    PC_E_VER   = 0x103,
    PC_E_BOUNDS= 0x104,
    PC_E_CRC   = 0x105,
    PC_E_DIGEST= 0x106,
    PC_E_STATE = 0x107,
    PC_E_BUSY  = 0x108,
    PC_E_RANGE = 0x109,
    PC_E_BIG   = 0x10A
};

struct pc_hdr  { uint32_t magic; uint16_t version; uint16_t flags; uint32_t count;
                 uint32_t paylen; uint32_t tbl_rel; uint32_t crc; };
struct pc_ent  { uint32_t id; uint32_t off; uint32_t len; };
struct pc_hash { uint32_t a; uint32_t b; uint32_t total; };
struct pc_sm   { uint32_t state; uint32_t seen; };
struct pc_ref  { uint32_t rel; };

/* Globals must be NON-static, or gcc deletes the writes. */
uint8_t  g_logbuf[64];
uint32_t g_logpos;
uint32_t g_lock_taken;
const uint8_t g_testbuf[64] = { ____ };  /* first 24 bytes: a header that matches
                                            struct pc_hdr; rest zero. Any values. */

/* ===== 01 entry ===== */
NOIPA int32_t pc_process(const uint8_t *buf, uint32_t len);
NOIPA int32_t ctl_main(void)
{
    return pc_process(g_testbuf, ____);          /* size of g_testbuf */
}

/* ===== 02-03 logging sink (no strings inside) ===== */
NOIPA void pc_log(const char *msg)
{
    uint32_t i = 0;
    while (msg[i] != ____) {                      /* end of string */
        g_logbuf[g_logpos & ____] = (uint8_t)msg[i];   /* ring mask for 64 bytes */
        g_logpos = g_logpos + 1u;
        i = i + 1u;
    }
}

NOIPA void pc_log_hex(const char *msg, uint32_t v)
{
    int32_t shift;
    uint32_t d;
    pc_log(msg);
    for (shift = ____; shift >= 0; shift = shift - 4) {   /* top nibble first */
        d = (v >> shift) & ____;                           /* one nibble */
        g_logbuf[g_logpos & 63u] = (uint8_t)((d < 10u) ? (____ + d) : (____ + d)); /* ASCII digit / letter */
        g_logpos = g_logpos + 1u;
    }
}

/* ===== 04-06 identical getters: THREE bodies must be byte-identical.
 *             pc_ref_spare is never called anywhere (canary 1). ===== */
NOIPA const uint8_t *pc_ref_hdr(const struct pc_ref *r)   { return (const uint8_t *)r + ____; }
NOIPA const uint8_t *pc_ref_tbl(const struct pc_ref *r)   { return (const uint8_t *)r + ____; }
NOIPA const uint8_t *pc_ref_spare(const struct pc_ref *r) { return (const uint8_t *)r + ____; }

/* ===== 07-08 field getters ===== */
NOIPA uint16_t pc_hdr_version(const struct pc_hdr *h) { return h->____; }
NOIPA uint32_t pc_hdr_count(const struct pc_hdr *h)   { return h->____; }

/* ===== 09-10 byte readers. pc_read_u16le is never called (canary 2) ===== */
NOIPA uint16_t pc_read_u16le(const uint8_t *p)
{
    return (uint16_t)(p[0] | (p[1] << ____));
}
NOIPA uint32_t pc_read_u32le(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << ____) | ((uint32_t)p[2] << ____) | ((uint32_t)p[3] << ____);
}

/* ===== 11-12 bounds (overflow-safe, no strings) ===== */
NOIPA int32_t pc_range_ok(uint32_t off, uint32_t len, uint32_t total)
{
    if (off > total) {
        return 0;
    }
    if (len > ____) {                 /* what is left after off, without overflow */
        return 0;
    }
    return 1;
}
NOIPA int32_t pc_is_aligned(uint32_t v, uint32_t align)
{
    if (align == 0u || (align & (align - 1u)) != ____) {   /* not a power of two */
        return 0;
    }
    return (v & ____) == 0u;
}

/* ===== 13-16 hash: INVENT everything. Do not use constants from FNV, murmur,
 *             xorshift, CRC, SHA, etc. ===== */
NOIPA uint32_t pc_mix32(uint32_t x)
{
    x = x ^ (x >> ____);
    x = x * ____u;                    /* random odd 32-bit */
    x = x ^ (x << ____);
    x = x * ____u;                    /* another random odd 32-bit */
    x = x ^ (x >> ____);
    return x;
}
NOIPA void pc_hash_init(struct pc_hash *h)
{
    h->a = ____u;                     /* random */
    h->b = ____u;                     /* random */
    h->total = 0u;
}
NOIPA void pc_hash_update(struct pc_hash *h, const uint8_t *d, uint32_t n)
{
    uint32_t i;
    uint32_t a = h->a;
    uint32_t b = h->b;
    for (i = 0; i < n; i++) {
        a = a ^ d[i];
        a = ((a << ____) | (a >> ____)) * ____u;   /* rotate left, then random odd multiply */
        b = b + a;
        b = (b << ____) | (b >> ____);             /* rotate left (shifts sum to 32) */
    }
    h->a = a;
    h->b = b;
    h->total = h->total + n;
}
NOIPA uint32_t pc_hash_final(struct pc_hash *h)
{
    return pc_mix32((h->a ^ h->total) + ____);     /* which field? */
}

/* ===== 17-19 checksums ===== */
NOIPA uint32_t pc_sum32(const uint8_t *buf, uint32_t len, uint32_t seed)
{
    uint32_t i;
    uint32_t s = seed;
    for (i = 0; i < len; i++) {
        s = ((s << ____) | (s >> ____)) + buf[i];  /* rotate left (shifts sum to 32), then add byte */
    }
    return s;
}
/* thin wrapper: must end up as XOR on the stack arg + jmp (same arg count) */
NOIPA uint32_t pc_checksum_buf(const uint8_t *buf, uint32_t len, uint32_t seed)
{
    return pc_sum32(buf, len, seed ^ ____u);       /* random */
}
/* 16-bit CRC, MSB first, YOUR polynomial (odd, not 0x1021 / 0x8005 / 0xA001 etc.) */
NOIPA uint16_t pc_crc16(const uint8_t *buf, uint32_t len, uint16_t init)
{
    uint16_t crc = init;
    uint32_t i;
    uint32_t b;
    for (i = 0; i < len; i++) {
        crc = (uint16_t)(crc ^ ((uint16_t)buf[i] << ____));
        for (b = 0; b < ____; b++) {
            if ((crc & ____u) != 0u) {                     /* top bit */
                crc = (uint16_t)((crc << 1) ^ ____u);      /* YOUR polynomial */
            } else {
                crc = (uint16_t)(crc << 1);
            }
        }
    }
    return crc;
}
/* STANDARD 8-bit CRC on purpose (poly 0x07, init 0, MSB first): tests algorithm
 * knowledge, separate from "remembering vboot". Tag it std in your key. */
NOIPA uint8_t pc_crc8(const uint8_t *buf, uint32_t len)
{
    uint8_t crc = 0;
    uint32_t i;
    uint32_t b;
    for (i = 0; i < len; i++) {
        crc = (uint8_t)(crc ^ buf[i]);
        for (b = 0; b < 8; b++) {
            if ((crc & ____u) != 0u) {
                crc = (uint8_t)((crc << 1) ^ ____u);
            } else {
                crc = (uint8_t)(crc << 1);
            }
        }
    }
    return crc;
}

/* ===== 20-21 LOOKALIKES (look like CRC / safe-compare idioms, are not) ===== */
/* shift-register whitening, NOT a CRC: shifts the state right, XORs the state
 * into the data byte. Tap mask 0xB8 is fine. */
NOIPA void pc_lfsr_whiten(uint8_t *buf, uint32_t len, uint8_t seed)
{
    uint8_t s = seed;
    uint32_t i;
    uint32_t b;
    for (i = 0; i < len; i++) {
        for (b = 0; b < 8; b++) {
            uint8_t lsb = (uint8_t)(s & 1u);
            s = (uint8_t)(s >> 1);
            if (lsb != 0u) {
                s = (uint8_t)(s ^ ____u);
            }
        }
        buf[i] = (uint8_t)(buf[i] ^ ____);          /* which variable? */
    }
}
/* constant-time equality: accumulate XOR, no early exit */
NOIPA int32_t pc_bytes_equal(const uint8_t *a, const uint8_t *b, uint32_t n)
{
    uint32_t i;
    uint32_t acc = 0;
    for (i = 0; i < n; i++) {
        acc = acc | (uint32_t)(a[i] ^ ____);
    }
    return acc == ____;
}

/* ===== 22-24 stubs and thunks ===== */
NOIPA void pc_release(void *p) { (void)p; }        /* keep empty */
NOIPA int32_t pc_validate(const uint8_t *buf, uint32_t len, uint32_t flags);
NOIPA int32_t pc_check_all(const uint8_t *buf, uint32_t len, uint32_t flags)
{
    return pc_validate(buf, len, flags | ____u);   /* one flag bit */
}
NOIPA int32_t pc_lock_once(void)                   /* STRING */
{
    if (g_lock_taken != 0u) {
        pc_log("____");                            /* your wording: already locked */
        return PC_E_BUSY;
    }
    g_lock_taken = ____u;
    return PC_OK;
}

/* ===== 25-27 header checks (each has a log string) ===== */
NOIPA int32_t pc_check_magic(const struct pc_hdr *h)    /* STRING */
{
    if (h->magic != ____) {                        /* which macro? */
        pc_log("____");                            /* wrong magic */
        return PC_E_MAGIC;
    }
    return PC_OK;
}
NOIPA int32_t pc_check_version(const struct pc_hdr *h) /* STRING (uses pc_log_hex) */
{
    uint16_t v = pc_hdr_version(h);
    if (v < ____u || v > ____u) {                  /* accept a small range, e.g. 2..5 */
        pc_log_hex("____", v);                     /* your wording, ends with a space */
        return PC_E_VER;
    }
    return PC_OK;
}
NOIPA int32_t pc_check_bounds(const struct pc_hdr *h, uint32_t total)  /* STRING */
{
    if (pc_range_ok(PC_HDR_SIZE, h->count * ____, total) == 0) {   /* entry size macro */
        pc_log("____");                            /* table does not fit */
        return PC_E_BOUNDS;
    }
    return PC_OK;
}

/* ===== 28-31 parsers ===== */
NOIPA int32_t pc_parse_hdr(const uint8_t *buf, uint32_t len, struct pc_hdr *out)  /* STRING */
{
    if (len < ____) {                              /* header size macro */
        pc_log("____");                            /* too short */
        return PC_E_SHORT;
    }
    out->magic   = pc_read_u32le(buf);
    out->version = (uint16_t)(buf[4] | (buf[5] << 8));    /* NOT pc_read_u16le (it must stay uncalled) */
    out->flags   = (uint16_t)(buf[6] | (buf[7] << 8));
    out->count   = pc_read_u32le(buf + ____);
    out->paylen  = pc_read_u32le(buf + ____);
    out->tbl_rel = pc_read_u32le(buf + ____);
    out->crc     = pc_read_u32le(buf + ____);
    return PC_OK;
}
NOIPA int32_t pc_parse_entry(const uint8_t *buf, uint32_t len, uint32_t idx, struct pc_ent *out) /* STRING */
{
    uint32_t off = PC_HDR_SIZE + idx * ____;
    if (pc_range_ok(off, PC_ENT_SIZE, len) == 0) {
        pc_log("____");                            /* index out of range */
        return PC_E_RANGE;
    }
    out->id  = pc_read_u32le(buf + off);
    out->off = pc_read_u32le(buf + off + ____);
    out->len = pc_read_u32le(buf + off + ____);
    return PC_OK;
}
NOIPA int32_t pc_find_entry(const uint8_t *tbl, uint32_t count, uint32_t id)
{
    uint32_t i;
    for (i = 0; i < count; i++) {
        if (pc_read_u32le(tbl + i * ____) == id) {
            return (int32_t)i;
        }
    }
    return ____;                                   /* not found */
}
/* type byte, length byte, value. Returns 0 ok, -1 bad. Advances *pos. */
NOIPA int32_t pc_next_tlv(const uint8_t *buf, uint32_t len, uint32_t *pos, uint8_t *type, uint32_t *vlen)
{
    uint32_t p = *pos;
    if (pc_range_ok(p, ____, len) == 0) {          /* type + length bytes */
        return -1;
    }
    *type = buf[p];
    *vlen = buf[p + 1u];
    if (pc_range_ok(p + 2u, *vlen, len) == 0) {
        return -1;
    }
    *pos = p + ____ + *vlen;
    return 0;
}

/* ===== 32-34 state machine: states 0 idle, 1 got-header, 2 in-body, 3 done, 4 fail.
 *             events 0..3. Fill the transitions you want, keep 5 states. ===== */
NOIPA void pc_sm_reset(struct pc_sm *s)
{
    s->state = ____u;
    s->seen = 0u;
}
NOIPA uint32_t pc_sm_step(struct pc_sm *s, uint8_t ev)
{
    switch (s->state) {
    case 0:
        if (ev == ____u) {
            s->state = 1u;
        }
        break;
    case 1:
        if (ev == ____u) {
            s->state = 2u;
        } else if (ev == ____u) {
            s->state = 0u;
        } else {
            s->state = 4u;
        }
        break;
    case 2:
        if (ev == ____u) {
            s->state = 3u;
        } else if (ev == ____u) {
            s->seen = s->seen + 1u;
        } else {
            s->state = 4u;
        }
        break;
    default:
        break;
    }
    return s->state;
}
NOIPA int32_t pc_sm_run(struct pc_sm *s, const uint8_t *evs, uint32_t n)   /* STRING */
{
    uint32_t i;
    pc_sm_reset(s);
    for (i = 0; i < n; i++) {
        if (pc_sm_step(s, evs[i]) == ____u) {      /* the fail state */
            pc_log("____");                        /* bad transition */
            return PC_E_STATE;
        }
    }
    return (s->state == ____u) ? PC_OK : PC_E_STATE;   /* done state */
}

/* ===== 35-37 verifiers ===== */
NOIPA int32_t pc_crc_verify(const uint8_t *buf, uint32_t len, uint32_t expected)  /* STRING */
{
    if ((uint32_t)pc_crc16(buf, len, ____u) != expected) {   /* init value */
        pc_log("____");                            /* crc wrong */
        return PC_E_CRC;
    }
    return PC_OK;
}
NOIPA int32_t pc_digest_verify(const uint8_t *buf, uint32_t len, const uint8_t *expected4)  /* STRING */
{
    struct pc_hash h;
    uint32_t d;
    pc_hash_init(&h);
    pc_hash_update(&h, buf, len);
    d = pc_hash_final(&h);
    if (pc_bytes_equal((const uint8_t *)&d, expected4, ____u) == 0) {   /* 4 bytes */
        pc_log("____");                            /* digest wrong */
        return PC_E_DIGEST;
    }
    return PC_OK;
}
NOIPA int32_t pc_load_payload(const uint8_t *buf, const struct pc_hdr *h, uint8_t *dst, uint32_t dstmax)  /* STRING */
{
    uint32_t i;
    if (h->paylen > dstmax) {
        pc_log("____");                            /* too large */
        return PC_E_BIG;
    }
    if (pc_is_aligned((uint32_t)(uintptr_t)dst, ____u) == 0) {
        return PC_E_RANGE;
    }
    for (i = 0; i < h->paylen; i++) {
        dst[i] = buf[PC_HDR_SIZE + i];
    }
    if ((h->flags & ____u) != 0u) {                /* "scrambled" flag bit, not the bit pc_check_all uses */
        pc_lfsr_whiten(dst, h->paylen, ____u);     /* seed byte */
    }
    return PC_OK;
}
NOIPA const char *pc_status_text(int32_t code)     /* STRING TABLE */
{
    switch (code) {
    case PC_OK:      return "____";
    case PC_E_SHORT: return "____";
    case PC_E_MAGIC: return "____";
    case PC_E_VER:   return "____";
    case PC_E_CRC:   return "____";
    default:         return "____";
    }
}

/* ===== 38-39 top level ===== */
NOIPA int32_t pc_validate(const uint8_t *buf, uint32_t len, uint32_t flags)  /* STRING */
{
    struct pc_hdr h;
    int32_t rc = pc_parse_hdr(buf, len, &h);
    if (rc != PC_OK) {
        return rc;
    }
    rc = pc_check_magic(&h);
    if (rc != PC_OK) {
        return rc;
    }
    rc = pc_check_version(&h);
    if (rc != PC_OK) {
        return rc;
    }
    rc = pc_check_bounds(&h, len);
    if (rc != PC_OK) {
        return rc;
    }
    if ((flags & ____u) != 0u) {                   /* same bit pc_check_all sets */
        rc = pc_crc_verify(buf + PC_HDR_SIZE, h.paylen, h.crc);
        if (rc != PC_OK) {
            return rc;
        }
    }
    pc_log("____");                                /* success */
    return PC_OK;
}
NOIPA int32_t pc_process(const uint8_t *buf, uint32_t len)   /* STRING */
{
    struct pc_hdr h;
    struct pc_ent e;
    struct pc_sm sm;
    uint8_t scratch[32];
    uint32_t pos = PC_HDR_SIZE;
    uint8_t type;
    uint32_t vlen;
    uint32_t sum;
    int32_t rc;
    int32_t idx;
    const uint8_t *tbl;

    rc = pc_lock_once();
    if (rc != PC_OK) {
        return rc;
    }
    rc = pc_check_all(buf, len, 0u);
    if (rc != PC_OK) {
        pc_log(pc_status_text(rc));
        return rc;
    }
    pc_parse_hdr(buf, len, &h);
    tbl = pc_ref_tbl((const struct pc_ref *)(buf + ____));        /* offset of tbl_rel */
    idx = pc_find_entry(tbl, pc_hdr_count(&h), ____u);           /* an entry id */
    if (idx >= 0) {
        pc_parse_entry(buf, len, (uint32_t)idx, &e);
    }
    sum = pc_checksum_buf(pc_ref_hdr((const struct pc_ref *)(buf + ____)), ____u, 1u);
    while (pc_next_tlv(buf, len, &pos, &type, &vlen) == 0) {
        sum = sum + pc_crc8(buf + pos - vlen, vlen);
    }
    rc = pc_load_payload(buf, &h, scratch, ____u);               /* sizeof scratch */
    if (rc == PC_OK) {
        rc = pc_digest_verify(scratch, h.paylen, buf + ____);    /* offset of crc field */
    }
    if (rc == PC_OK) {
        rc = pc_sm_run(&sm, buf + PC_HDR_SIZE, ____u);
    }
    pc_release(scratch);
    if (rc != PC_OK) {
        return rc;
    }
    pc_log("____");                                /* finished */
    return (int32_t)(sum & ____u);
}
