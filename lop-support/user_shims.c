#ifdef __cplusplus
extern "C" {
#endif
#define _UNIX03_SOURCE
#define _XOPEN_SOURCE 600
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>
extern int getpwuid_r(uid_t, struct passwd *, char *, size_t, struct passwd **);
extern int getgrgid_r(gid_t, struct group *, char *, size_t, struct group **);
int _posix_getpwuid_r(uid_t uid, struct passwd *pwd, char *buf, size_t buflen, struct passwd **result) {
    return getpwuid_r(uid, pwd, buf, buflen, result);
}
int _posix_getgrgid_r(gid_t gid, struct group *grp, char *buf, size_t buflen, struct group **result) {
    return getgrgid_r(gid, grp, buf, buflen, result);
}
#ifdef __cplusplus
}
#endif

/* z/OS LE has no _posix_getpw*_r/_posix_getgr*_r symbols (the libc-zos
 * overlay declares them via link_name); implement them over the plain
 * (non-reentrant) LE functions. Single-threaded CLI usage: acceptable. */
#include <pwd.h>
#include <grp.h>
#include <sys/types.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

static int copy_pw(struct passwd *in, struct passwd *pwd, char *buf, size_t buflen, struct passwd **result) {
    if (!in) { *result = NULL; return ENOENT; }
    /* z/OS struct passwd: pw_name, pw_uid, pw_gid, pw_dir, pw_shell only */
    size_t need = strlen(in->pw_name) + 1 + strlen(in->pw_dir) + 1 + strlen(in->pw_shell) + 1;
    if (need > buflen) { *result = NULL; return ERANGE; }
    char *p = buf;
    pwd->pw_name = strcpy(p, in->pw_name); p += strlen(in->pw_name) + 1;
    pwd->pw_dir = strcpy(p, in->pw_dir); p += strlen(in->pw_dir) + 1;
    pwd->pw_shell = strcpy(p, in->pw_shell);
    pwd->pw_uid = in->pw_uid;
    pwd->pw_gid = in->pw_gid;
    *result = pwd;
    return 0;
}

static int copy_gr(struct group *in, struct group *grp, char *buf, size_t buflen, struct group **result) {
    if (!in) { *result = NULL; return ENOENT; }
    size_t need = strlen(in->gr_name) + 1;
    int n = 0;
    while (in->gr_mem && in->gr_mem[n]) { need += strlen(in->gr_mem[n]) + 1; n++; }
    if (need > buflen) { *result = NULL; return ERANGE; }
    char *p = buf;
    grp->gr_name = strcpy(p, in->gr_name);
    grp->gr_gid = in->gr_gid;
    if (n == 0) {
        static char *empty[1] = {NULL};
        grp->gr_mem = empty;
    } else {
        grp->gr_mem = (char **)malloc(sizeof(char *) * (n + 1));
        for (int i = 0; i < n; i++) {
            grp->gr_mem[i] = strcpy(p, in->gr_mem[i]); p += strlen(in->gr_mem[i]) + 1;
        }
        grp->gr_mem[n] = NULL;
    }
    *result = grp;
    return 0;
}

int _posix_getpwnam_r(const char *name, struct passwd *pwd, char *buf, size_t buflen, struct passwd **result) {
    return copy_pw(getpwnam(name), pwd, buf, buflen, result);
}
int _posix_getgrnam_r(const char *name, struct group *grp, char *buf, size_t buflen, struct group **result) {
    return copy_gr(getgrnam(name), grp, buf, buflen, result);
}

