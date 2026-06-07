#include <stdio.h>

#include <unistd.h>
#include <stdlib.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>

#define CYAN  "\x1b[94m"
#define GREEN "\x1b[32m"
#define RED   "\x1b[31m"
#define BLUE  "\x1b[34m"
#define RESET "\x1b[0m"

#define SEPARATOR CYAN " | " RESET
#define SIZE 256

static void get_hostname(char * dest) {
	if (gethostname(dest, SIZE) == -1) perror("gethostname");
}
static void get_username(char * dest) {
	char * name; 
	if ((name = getlogin()) == NULL) return;

	int i = 0;
	while (name[i] != 0 && i < SIZE - 1) {
		dest[i] = name[i];
		i++;
	}
}
static void get_kernel(char * dest) {
	struct utsname name;	

	if (uname(&name) == -1) {
		perror("uname");
		return;
	}
	int i = 0;

	while (name.release[i] != 0) {
		dest[i] = name.release[i];
		i++;
	}
}
static void get_uptime(char * dest) {
	struct sysinfo buffer;
	if (sysinfo(&buffer) == -1) {
		perror("sysinfo");
		return;
	}

	long uptime  = buffer.uptime;
	long days    = uptime   / (60 * 60 * 24);
	uptime                  %= (60 * 60 * 24);

	long hours   = uptime   / (60 * 60);
	uptime                  %= (60 * 60);

	long minutes = uptime   / 60;
	uptime                  %= 60;

	long seconds = uptime;

	if (days == 0 && hours == 0 && minutes == 0) sprintf(dest, "%ldm", minutes);
	else if (days != 0)                          sprintf(dest, "%ldd", days);
	else if (hours == 0)                         sprintf(dest, "%ldm%lds", minutes, seconds);
	else                                         sprintf(dest, "%ldh%ldm", hours, minutes);
}
static void get_shell(char * dest) {
	char * path = getenv("SHELL");

	char * slash = path;
	int i = 0;
	while (path[i] != 0) {
		if (path[i] == '/') slash = path + i;
		i++;
	}

	int j = 1;
	while (slash[j] != 0) {
		dest[j - 1] = slash[j];
		j++;
	}
}


int main() {
	char hostname[SIZE] = {0};
	char username[SIZE] = {0};
	char kernel[SIZE]   = {0};
	char uptime[SIZE]   = {0};
	char shell[SIZE]    = {0};


	get_hostname(hostname);
	get_username(username);
	get_kernel(kernel);
	get_uptime(uptime);
	get_shell(shell);

	printf("    " GREEN "%s" RED "@" BLUE "%s" RESET SEPARATOR "%s Linux" SEPARATOR "%s" SEPARATOR "%s\n", username, hostname, kernel, shell, uptime);

	return 0;
}
