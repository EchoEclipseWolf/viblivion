// File src: inferred.
// Behaviour or data layout that differs between patches is written as
//     #if OBLIVION_VERSION >= OBLIVION_1_1_511  ...  #endif
// The 1.2 layout starts at 1.2.0214 (both 1.2 builds are VS2005 and share it): gate pre-1.2 code with
//     #if OBLIVION_VERSION < OBLIVION_1_2_0214
// and use == OBLIVION_1_2_0214 only for what 1.2.0416 changed.
// Codegen-only differences between the compilers must not use these: they need a spelling that
// matches under both compilers.
#ifndef OBLIVION_VERSION_H
#define OBLIVION_VERSION_H

#define OBLIVION_1_0_228  0x01000228  // 2006-02-28, VS2003 13.10.3077
#define OBLIVION_1_1_425  0x01010425  // 2006-04-25, VS2003 13.10.3077
#define OBLIVION_1_1_511  0x01010511  // 2006-05-11, VS2003 13.10.3077
#define OBLIVION_1_2_0214 0x01020214  // 2007-02-15, VS2005 14.00.50727.42
#define OBLIVION_1_2_0416 0x01020416  // 2007-04-16, VS2005 14.00.50727.42

#ifndef OBLIVION_VERSION
#define OBLIVION_VERSION OBLIVION_1_2_0416
#endif

// Bethesda's files changed between patches, so the number differs per build: 1.2, 1.1 (measured
// against 1.1.511), 1.0.228.
#if OBLIVION_VERSION >= OBLIVION_1_2_0214
#define OBLIVION_SRC_LINE(l12, l11, l10) (l12)
#elif OBLIVION_VERSION >= OBLIVION_1_1_425
#define OBLIVION_SRC_LINE(l12, l11, l10) (l11)
#else
#define OBLIVION_SRC_LINE(l12, l11, l10) (l10)
#endif
// Any other value that changed between patches (pass ids, list sizes).
#define OBLIVION_PER_VERSION(v12, v11, v10) OBLIVION_SRC_LINE(v12, v11, v10)

#endif
