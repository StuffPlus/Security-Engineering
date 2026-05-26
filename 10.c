#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <pwd.h>
#include <sys/errno.h>
#include <netdb.h>
////#include <portlock.h>                           // For locking & releasing ports
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define BUFSIZE 32768
#define DEBUG

void cleanup_children(int sig)
{
  int status;
  while (waitpid(-1, &status, WNOHANG) >= 0);
}

int handle_tcp_request(void)
{
  char data[BUFSIZE];
  int pos = 0;
  int bytes_read = 0;

  printf("Waiting for data stream...\n");
  fflush(stdout);
  pos = 0;
  while ((bytes_read = read(0, &data[pos], 1)) > 0) {
    pos++;
    if (data[pos - 1] == 0x0a) {
      data[pos - 1] = '\0';
      break;
    }
  }
  if (bytes_read < 0) {
    fprintf(stderr, "ERROR: Read operation failed: %s\n", strerror(errno));
    return 1;
  }

  data[pos] = '\0';
  printf("Data Received: %s\n", data);
  printf("Processing Complete!\n");
  fflush(stdout);
  return 0;
}


int handle_udp_request(int sockfd, struct sockaddr_in *client_addr, char* msg, int len)
{
  int read_ret = 0;
  int write_ret = 0;
  char response[BUFSIZE];

#ifdef DEBUG
  fprintf(stderr, "DEBUG: Datagram received from %s:%d\n",
          inet_ntoa(client_addr->sin_addr), ntohs(client_addr->sin_port));
#endif
  write_ret = write(1, msg, len);
  if (write_ret != len) {
    fprintf(stderr, "ERROR: Failed to write to output: %s\n", strerror(errno));
    return 1;
  }
 return 0;
}

static void clear_environment(char *envp[]) {
  while (*envp) {
        while (**envp) {
                **envp = 0;
                (*envp)++;
        }
        envp++;
  }
}

static unsigned generate_random(unsigned max) {
  int fd;
  unsigned rnd;

  fd = open("/dev/urandom", O_RDONLY);
  if (fd < 0) {
        perror("Failed to open random device");
        exit(1);
  } // Fixed missing brace here
 if (read(fd, &rnd, sizeof(rnd)) != sizeof(rnd)) {
        perror("Failed to read random data");
        exit(1);
  }

  if (close(fd) < 0) {
        perror("Failed to close random device");
        exit(1);
  }

  return ((unsigned long long) rnd * max) >> 32;
}
int main(int argc, char *argv[], char *envp[])
{
  int sockfd;
  struct sockaddr_in client_addr;
  struct sockaddr_in server_addr;
  int newsockfd;
  unsigned int client_len;
  char *port = NULL;
  char *protocol = "tcp";
  int i;
  int pid;
  int on = 1;
  int type;
  struct protoent *ppe;
  int read_ret = 0;
  char buffer[BUFSIZE];

  clear_environment(envp);
  alloca(generate_random(16384));

  i = 1;
  while (i < argc) {
    if (!strcmp(argv[i], "-p")) {
      i++;
      if (argv[i] == NULL) {
        fprintf(stderr, "Port number required\n");
        return 1;
      }
      port = argv[i];
      i++;
      continue;
    }
    else if (!strcmp(argv[i], "-t")) {
      i++;
      if (argv[i] == NULL) {
        fprintf(stderr, "Protocol type required\n");
        return 1;
      }
      protocol = argv[i];
      i++;
      continue;
    }
    else {
      fprintf(stderr, "Unrecognised option %s\n", argv[i]);
      return 1;
    }
  }

  if (port == NULL) {
    fprintf(stderr, "Port number must be specified\n");
    return 1;
  }

  // Mock portlock for compilation if header missing, or assume it exists on target
  // if (check_port_lock(port) < 0) { return 1; } 

#ifdef DEBUG
  fprintf(stderr, "Starting server on port %s\n", port);
#endif

  bzero((char *) &server_addr, sizeof(server_addr));
  server_addr.sin_addr.s_addr = INADDR_ANY;
  server_addr.sin_family = AF_INET;
  if ((server_addr.sin_port = htons((u_short)atoi(port))) == 0) {
    fprintf(stderr, "Invalid port: %s\n", port);
        // release_port_lock();
    return 1;
  }

  if (strcmp(protocol, "udp") == 0) {
    type = SOCK_DGRAM;
  }
  else if (strcmp(protocol, "tcp") == 0) {
    type = SOCK_STREAM;
  }
  else {
    fprintf(stderr, "ERROR: Unknown protocol specified: \"%s\"\n", protocol);
        // release_port_lock();
    return 1;
  }

  if ((ppe = getprotobyname(protocol)) == 0) {
    fprintf(stderr, "ERROR: Cannot retrieve protocol information for \"%s\"\n", protocol);
  }

  sockfd = socket(PF_INET, type, ppe->p_proto);
  if (sockfd < 0) {
    fprintf(stderr, "ERROR: Cannot create socket: %s\n", strerror(errno));
        // release_port_lock();
    return 1;
  }

  on = 1;
  if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (char *)&on, sizeof(on)) == -1) {
    fprintf(stderr, "ERROR: Cannot set socket option: %s\n", strerror(errno));
        // release_port_lock();
    return 1;
  }

  if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr))) {
    fprintf(stderr, "ERROR: Cannot bind socket: %s\n", strerror(errno));
        // release_port_lock();
    return 1;
  }

  if (type == SOCK_STREAM) {
    if (listen(sockfd, 5)) {
      fprintf(stderr, "ERROR: Socket listen failed: %s\n", strerror(errno));
          // release_port_lock();
      return 1;
    }
  }

  (void) signal(SIGCHLD, cleanup_children);
if (type == SOCK_STREAM) {
    while (1) {
      client_len = sizeof(client_addr);
      newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
      if (newsockfd < 0) {
        fprintf(stderr, "ERROR: Connection accept failed: %s\n", strerror(errno));
        // release_port_lock();
        return 1;
      }
      pid = fork();
      if (pid < 0) {
        fprintf(stderr, "ERROR: Process fork failed: %s\n", strerror(errno));
        // release_port_lock();
        return 1;
      }
      if (pid == 0) {
        close(0);
        dup(newsockfd);
        close(1);
        dup(newsockfd);
        close(newsockfd);
        return(handle_tcp_request());
      }
      close(newsockfd);
    }
  } else if (type == SOCK_DGRAM) {
    while(1) {
      client_len = sizeof(client_addr);
      if ((read_ret = recvfrom(sockfd, buffer, BUFSIZE, 0, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        fprintf(stderr, "ERROR: Socket receive failed: %s\n", strerror(errno));
        // release_port_lock();
        return 1;
 }
      pid = fork();
      if (pid < 0) {
        fprintf(stderr, "ERROR: Process fork failed: %s\n", strerror(errno));
        // release_port_lock();
        return 1;
      }
      if (pid == 0) {
        return(handle_udp_request(sockfd, &client_addr, buffer, read_ret));
      }
    }
  } else {
    fprintf(stderr, "ERROR: Invalid socket type: %d\n", type);
        // release_port_lock();
    return 1;
  }
  // release_port_lock();
  return 0; /* Never reached */
}
