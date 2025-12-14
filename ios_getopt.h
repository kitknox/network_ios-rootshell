#ifndef IOS_GETOPT_H
#define IOS_GETOPT_H

/*
 * Minimal, thread-local getopt/getopt_long replacement for ios_system.
 *
 * Rationale: Darwin getopt uses process-global state (optind/optarg/optopt/opterr),
 * which breaks when multiple commands are executed concurrently in the same process.
 *
 * This header provides per-translation-unit, per-thread state and parsers.
 * All state is `static __thread`, so commands compiled in separate translation
 * units do not interfere with each other.
 */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Public (macro-mapped) state, matching POSIX getopt globals.
 *
 * Note: these are intentionally `static` to avoid requiring a new object file
 * to be added to the Xcode project; each command TU gets its own state.
 */
static __thread int ios_optind = 1;
static __thread int ios_opterr = 1;
static __thread int ios_optopt = 0;
static __thread char *ios_optarg = NULL;

/*
 * BSD optreset semantics (used by some upstream codebases); when set, parsing
 * restarts as if fresh.
 */
static __thread int ios_optreset = 0;

static __thread const char *ios__nextchar = NULL;

static inline void
ios__getopt_reset_state(void) {
	ios__nextchar = NULL;
	ios_optarg = NULL;
	ios_optopt = 0;
}

static inline int
ios_getopt(int argc, char * const argv[], const char *optstring) {
	const char *optdecl;

	if (ios_optreset) {
		ios_optreset = 0;
		ios_optind = 1;
		ios__getopt_reset_state();
	}

	ios_optarg = NULL;

	if (ios__nextchar == NULL || *ios__nextchar == '\0') {
		if (ios_optind >= argc)
			return -1;

		const char *current = argv[ios_optind];
		if (current == NULL || current[0] != '-' || current[1] == '\0')
			return -1;

		if (current[0] == '-' && current[1] == '-' && current[2] == '\0') {
			ios_optind++;
			return -1;
		}

		ios__nextchar = current + 1;
	}

	int c = (unsigned char)*ios__nextchar++;
	if (c == ':' || c == '?' || c == '\0')
		goto badopt;

	optdecl = optstring;
	for (; *optdecl != '\0'; optdecl++) {
		if (*optdecl == c)
			break;
	}
	if (*optdecl == '\0')
		goto badopt;

	if (optdecl[1] == ':') {
		/* Option takes argument (required). */
		if (*ios__nextchar != '\0') {
			ios_optarg = (char *)ios__nextchar;
			ios__nextchar = NULL;
			ios_optind++;
		} else if (ios_optind + 1 < argc) {
			ios_optarg = argv[ios_optind + 1];
			ios__nextchar = NULL;
			ios_optind += 2;
		} else {
			ios_optopt = c;
			ios__nextchar = NULL;
			ios_optind++;
			return (optstring[0] == ':') ? ':' : '?';
		}
	} else {
		/* No argument. */
		if (*ios__nextchar == '\0') {
			ios__nextchar = NULL;
			ios_optind++;
		}
	}

	return c;

badopt:
	ios_optopt = c;
	if (ios__nextchar == NULL || *ios__nextchar == '\0') {
		ios__nextchar = NULL;
		ios_optind++;
	}
	return '?';
}

/*
 * getopt_long / getopt_long_only support.
 *
 * This is intentionally minimal and supports the subset used by this repo:
 * - `--name` / `--name=value`
 * - `required_argument`, `no_argument`, and `optional_argument`
 * - Returns `val` when `flag == NULL`, otherwise sets *flag = val and returns 0.
 */

#include <getopt.h>
#include <string.h>

static inline int
ios__match_longopt(const char *arg, const struct option *longopts,
                   int *longindex, const struct option **matched,
                   const char **value_out) {
	const char *name_start = arg;
	const char *eq = strchr(arg, '=');
	size_t namelen = (eq == NULL) ? strlen(arg) : (size_t)(eq - arg);

	*matched = NULL;
	*value_out = (eq == NULL) ? NULL : (eq + 1);

	for (int i = 0; longopts[i].name != NULL; i++) {
		if (strlen(longopts[i].name) == namelen &&
		    strncmp(longopts[i].name, name_start, namelen) == 0) {
			*matched = &longopts[i];
			if (longindex != NULL)
				*longindex = i;
			return 1;
		}
	}
	return 0;
}

static inline int
ios_getopt_long(int argc, char * const argv[], const char *optstring,
                const struct option *longopts, int *longindex) {
	if (ios_optreset) {
		ios_optreset = 0;
		ios_optind = 1;
		ios__getopt_reset_state();
	}

	ios_optarg = NULL;

	if (ios_optind >= argc)
		return -1;

	const char *current = argv[ios_optind];
	if (current == NULL || current[0] != '-' || current[1] == '\0')
		return -1;

	if (current[1] != '-') {
		/* Short option; delegate to ios_getopt(). */
		return ios_getopt(argc, argv, optstring);
	}

	/* Long option. */
	if (current[2] == '\0') {
		ios_optind++;
		return -1;
	}

	const struct option *opt = NULL;
	const char *value = NULL;
	if (!ios__match_longopt(current + 2, longopts, longindex, &opt, &value)) {
		ios_optind++;
		return '?';
	}

	switch (opt->has_arg) {
	case no_argument:
		if (value != NULL)
			return '?';
		ios_optarg = NULL;
		break;
	case required_argument:
		if (value != NULL) {
			ios_optarg = (char *)value;
		} else if (ios_optind + 1 < argc) {
			ios_optarg = argv[ios_optind + 1];
			ios_optind++;
		} else {
			return (optstring && optstring[0] == ':') ? ':' : '?';
		}
		break;
	case optional_argument:
		ios_optarg = (value != NULL) ? (char *)value : NULL;
		break;
	default:
		return '?';
	}

	ios_optind++;

	if (opt->flag != NULL) {
		*(opt->flag) = opt->val;
		return 0;
	}
	return opt->val;
}

static inline int
ios_getopt_long_only(int argc, char * const argv[], const char *optstring,
                     const struct option *longopts, int *longindex) {
	/* This codebase uses getopt_long(), not getopt_long_only(); keep simple. */
	return ios_getopt_long(argc, argv, optstring, longopts, longindex);
}

#ifdef __cplusplus
}
#endif

#endif /* IOS_GETOPT_H */
