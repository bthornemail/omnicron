#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/types.h>

#if defined(_WIN32)
#include <direct.h>
#define mkdir_p(path) _mkdir(path)
#else
#define mkdir_p(path) mkdir((path), 0775)
#endif

#define OMNICRON_METATRON_RAIL UINT64_C(0x1D1D1D1D1D1D1D1D)
#define OMNICRON_STATIC_AXIS UINT64_C(0xFF001C1D1E1F20FF)

typedef struct {
    const char *name;
    const char *tier;
    const char *role;
    uint64_t seed;
} OmnicronArtifact;

static uint64_t rotl64(uint64_t value, unsigned shift) {
    shift &= 63U;
    return shift == 0U ? value : ((value << shift) | (value >> (64U - shift)));
}

static uint64_t rotr64(uint64_t value, unsigned shift) {
    shift &= 63U;
    return shift == 0U ? value : ((value >> shift) | (value << (64U - shift)));
}

static uint64_t omnicron_step(uint64_t input, uint64_t axis) {
    const uint64_t left_torque = rotl64(input, 1U);
    const uint64_t right_torque = rotr64(axis, 2U);
    return (left_torque ^ right_torque) ^ OMNICRON_METATRON_RAIL;
}

static int ensure_dir(const char *path) {
    if (mkdir_p(path) == 0) {
        return 0;
    }
    return errno == EEXIST ? 0 : -1;
}

static int write_artifact(const char *target_dir, const OmnicronArtifact *artifact) {
    char path[1024];
    const uint64_t register_word = omnicron_step(artifact->seed, OMNICRON_STATIC_AXIS);
    const uint64_t base_4320 = artifact->seed % UINT64_C(4320);
    const uint64_t surface_4320_2 = base_4320 * UINT64_C(4320);
    const uint64_t horizon_4320_4 = base_4320 * UINT64_C(4320) * UINT64_C(4320) * UINT64_C(4320);
    int written = snprintf(path, sizeof(path), "%s/%s", target_dir, artifact->name);
    if (written < 0 || (size_t)written >= sizeof(path)) {
        return -1;
    }

    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        return -1;
    }

    fprintf(file, "OMNICRON_LAYER3_ARTIFACT\n");
    fprintf(file, "name=%s\n", artifact->name);
    fprintf(file, "tier=%s\n", artifact->tier);
    fprintf(file, "role=%s\n", artifact->role);
    fprintf(file, "control_envelope=FF 00 1C 1D 1E 1F 20 FF\n");
    fprintf(file, "ruler_cascade_bits=128\n");
    fprintf(file, "payload_cascade_bits=128\n");
    fprintf(file, "accepted=0\n");
    fprintf(file, "validated=0\n");
    fprintf(file, "receipted=0\n");
    fprintf(file, "base_4320=%llu\n", (unsigned long long)base_4320);
    fprintf(file, "surface_4320_2=%llu\n", (unsigned long long)surface_4320_2);
    fprintf(file, "horizon_4320_4=%llu\n", (unsigned long long)horizon_4320_4);
    fprintf(file, "register_word=0x%016llX\n", (unsigned long long)register_word);
    fprintf(file, "source_port=../omnicron-port\n");
    fprintf(file, "source_lisp=../omnicron-lisp\n");
    fprintf(file, "source_isa=../omnicron-isa\n");
    fprintf(file, "source_canon=../omnicron-canon\n");

    return fclose(file);
}

int main(int argc, char **argv) {
    static const OmnicronArtifact artifacts[] = {
        {"modules.o", "-8 MODULES", "Octonion COBS-CONS matrix", UINT64_C(0x0000000000000008)},
        {"clauses.omi", "-7 CLAUSES", "Fano SEC source clauses", UINT64_C(0x0000000000000007)},
        {"clauses.imo", "-7 CLAUSES", "Fano SEC compiled clauses", UINT64_C(0x0000000000000107)},
        {"configurations.o", "-6 CONFIGURATIONS", "256-bit blackboard arrangements", UINT64_C(0x0000000000000006)},
        {"cons.o", "-5 CONS", "Folded OMI-IMO pair templates", UINT64_C(0x0000000000000005)},
        {"constructs.o", "-5 CONSTRUCTS", "Transport construct staging lane", UINT64_C(0x0000000000000505)},
        {"combinators.o", "-4 COMBINATORS", "24-vector chirality shifts", UINT64_C(0x0000000000000004)},
        {"closures.o", "-3 CLOSURES", "0x1E record closure witness", UINT64_C(0x0000000000000003)},
        {"facts.o", "-2 FACTS", "URI-CIDR scope bounds", UINT64_C(0x0000000000000002)},
        {"rules.o", "-1 RULES", "F-star gauge constraints", UINT64_C(0x0000000000000001)},
        {"kernel.o", "+/-1 KERNEL", "User-private register substrate", UINT64_C(0x0000000000001001)},
        {"system.omi", "+/-2 SYSTEM", "User-local declaration system-land", UINT64_C(0x0000000000002001)},
        {"system.imo", "+/-2 SYSTEM", "User-local compiled system-land", UINT64_C(0x0000000000002002)},
        {"user_land.o", "+/-3 USER", "User-public blackboard surface", UINT64_C(0x0000000000003001)},
        {"network.imo", "+/-4 NETWORK", "User-remote Omi-Port network horizon", UINT64_C(0x0000000000004001)},
        {"ruler-cascade.o", "256-BIT FRAME", "8 x 16-bit S0..S7 ruler cascade", UINT64_C(0x0000000000008016)},
        {"payload-cascade.o", "256-BIT FRAME", "4 x 32-bit REGISTER STACK CAR CDR", UINT64_C(0x0000000000004032)},
        {"authority-flags.o", "AUTHORITY FLAGS", "accepted=0 validated=0 receipted=0", UINT64_C(0x0000000000000000)},
        {"control-envelope.o", "CONTROL ENVELOPE", "FF 00 1C 1D 1E 1F 20 FF", OMNICRON_STATIC_AXIS},
        {"port-route.o", "PORT ROUTE", "Dormant F-star source-target route candidate", UINT64_C(0x00000000F0000000)},
        {"artifact-manifest.omi", "MANIFEST", "Flat 21-file Layer 3 artifact manifest", UINT64_C(0x0000000000000021)}
    };
    const char *target_dir = argc > 1 ? argv[1] : "../omnicron-epistemic-model/.omi";
    size_t i;

    if (ensure_dir(target_dir) != 0) {
        fprintf(stderr, "failed to create target directory %s: %s\n", target_dir, strerror(errno));
        return 2;
    }

    for (i = 0; i < sizeof(artifacts) / sizeof(artifacts[0]); ++i) {
        if (write_artifact(target_dir, &artifacts[i]) != 0) {
            fprintf(stderr, "failed to write %s/%s\n", target_dir, artifacts[i].name);
            return 3;
        }
    }

    printf("omnicron meta-compile emitted %zu flat artifacts into %s\n",
           sizeof(artifacts) / sizeof(artifacts[0]), target_dir);
    return 0;
}
