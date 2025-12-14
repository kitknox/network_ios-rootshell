#include <sys/types.h>
#include <sys/socket.h>      /* struct sockaddr */
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>      /* sockaddr_in */
#include <arpa/inet.h>
//#include <rpcsvc/ypclnt.h>   /* YP */
#include <ctype.h>           /* isspace() */
#include <string.h>

#include "host2ip.h"

static char rcsid[]  = "$Id: host2ip.c,v 1.1 1996/09/20 12:49:19 sho Exp $";
/*
* Return IP address given host name 'host'. Returns INADDR_ANY if not valid.
* NOTE: always include the correct function prototype,
*    extern int host2ip(char *host);
* is not correct and will cause memory problems.
*/
struct in_addr host2ip(char *host)
{
  struct in_addr in;
  struct addrinfo hints, *res = NULL;

  /* Strip leading white space. */
  if (host) {
    while (*host && isspace((int)*host)) host++;  
  }

  in.s_addr = INADDR_ANY;

  /* Check whether this is a dotted decimal. */
  if (!host) {
    return in;
  }
  else if (inet_pton(AF_INET, host, &in) == 1) {
    return in;
  }
  /* Attempt to resolve host name via DNS. */
  else {
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, NULL, &hints, &res) == 0 &&
        res != NULL &&
        res->ai_family == AF_INET &&
        res->ai_addrlen >= (socklen_t)sizeof(struct sockaddr_in)) {
      struct sockaddr_in *sin = (struct sockaddr_in *)res->ai_addr;
      in = sin->sin_addr;
    }
    if (res != NULL)
      freeaddrinfo(res);
  }
  /* As a last resort, try YP. */
//  else {
//    static char *domain = 0;  /* YP domain */
//    char *value;              /* key value */
//    int value_len;            /* length of returned value */
//
//    if (!domain) yp_get_default_domain(&domain);
//    if (yp_match(domain, "hosts.byname", host, strlen(host), &value, &value_len) == 0) {
//      in.s_addr = inet_addr(value);
//    } else {
//      /* Everything failed */
//      in.s_addr = INADDR_ANY;
//    }
//  }
  return in;
} /* host2ip */
