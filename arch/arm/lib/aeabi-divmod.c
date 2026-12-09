// SPDX-License-Identifier: GPL-2.0-only
/*
 * 64-bit division helpers required by the ARM EABI runtime.
 *
 * The ARM EABI defines __aeabi_uldivmod() and __aeabi_ldivmod() as the
 * entry points used by the compiler for 64-bit / 64-bit division and
 * modulo operations.  Normally these are provided by libgcc, but the
 * kernel does not link against libgcc, so we have to provide them here.
 *
 * The implementations delegate to div64_u64()/div64_s64(), which on
 * 32-bit ARM are out-of-line functions built on top of the 64/32-bit
 * __do_div64() assembly helper.  This avoids the compiler emitting a
 * recursive call back into __aeabi_uldivmod().
 *
 * The EABI calling convention returns the quotient in r0:r1 and the
 * remainder in r2:r3, which matches returning a struct of two 64-bit
 * values under the AAPCS.
 */

#include <linux/export.h>
#include <linux/math64.h>
#include <linux/types.h>

struct aeabi_uldivmod_result {
	u64 quot;
	u64 rem;
};

struct aeabi_ldivmod_result {
	s64 quot;
	s64 rem;
};

struct aeabi_uldivmod_result __aeabi_uldivmod(u64 n, u64 d)
{
	struct aeabi_uldivmod_result res;

	res.quot = div64_u64(n, d);
	res.rem = n - res.quot * d;

	return res;
}
EXPORT_SYMBOL(__aeabi_uldivmod);

struct aeabi_ldivmod_result __aeabi_ldivmod(s64 n, s64 d)
{
	struct aeabi_ldivmod_result res;

	res.quot = div64_s64(n, d);
	res.rem = n - res.quot * d;

	return res;
}
EXPORT_SYMBOL(__aeabi_ldivmod);
