#ifndef IOS_THREAD_GETOPT_H
#define IOS_THREAD_GETOPT_H
// Include after system headers. Only command entry points that use getopt
// should remap these names, since other files use optarg as a parameter name.
#ifdef __cplusplus
extern "C" {
#endif
int *ios_optind_ptr(void);
int *ios_opterr_ptr(void);
int *ios_optopt_ptr(void);
int *ios_optreset_ptr(void);
char **ios_optarg_ptr(void);
#ifdef __cplusplus
}
#endif

#define optind (*ios_optind_ptr())
#define opterr (*ios_opterr_ptr())
#define optopt (*ios_optopt_ptr())
#define optreset (*ios_optreset_ptr())
#define optarg (*ios_optarg_ptr())
#endif
