#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>

int main(int argc, char **argv) {
	struct iwreq request = {0};
	int fd, enable;

	if (argc != 2 || (strcmp(argv[1], "on") && strcmp(argv[1], "off"))) {
		fprintf(stderr, "Usage: %s on|off\n", argv[0]);
		return 1;
	}

	enable = strcmp(argv[1], "on") == 0;
	memcpy(request.ifr_name, "wlan0", sizeof("wlan0"));

	fd = socket(AF_INET, SOCK_DGRAM, 0);

	if (ioctl(fd, SIOCGIWPOWER, &request) == 0)
		printf("Last power saving: %s\n", request.u.power.disabled ? "off" : "on");
	else
		printf("Error: %s\n", strerror(errno));

	memset(&request.u.power, 0, sizeof(request.u.power));
	request.u.power.disabled = !enable;
	request.u.power.flags = enable ? IW_POWER_ALL_R : 0;

	if (ioctl(fd, SIOCSIWPOWER, &request) < 0) {
		perror("SIOCSIWPOWER");
		close(fd);
		return 1;
	}

	memset(&request.u.power, 0, sizeof(request.u.power));

	if (ioctl(fd, SIOCGIWPOWER, &request) == 0)
		printf("Curr mode: %s\n", request.u.power.disabled ? "off" : "on");
	else
		printf("Error: %s\n", strerror(errno));

	close(fd);
	return 0;
}
