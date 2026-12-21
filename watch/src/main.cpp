#include <arpa/inet.h>
#include <cerrno>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

// Linux Bluetooth RFCOMM definitions (avoids needing bluez-dev headers in sysroot)
#ifndef AF_BLUETOOTH
#define AF_BLUETOOTH 31
#endif
#ifndef BTPROTO_RFCOMM
#define BTPROTO_RFCOMM 3
#endif

struct sockaddr_rc {
    sa_family_t rc_family;
    uint8_t rc_bdaddr[6];
    uint8_t rc_channel;
};

static bool parse_bdaddr(const std::string& mac, uint8_t out[6]) {
    unsigned int b[6] = {};
    if (std::sscanf(mac.c_str(), "%x:%x:%x:%x:%x:%x",
                    &b[5], &b[4], &b[3], &b[2], &b[1], &b[0]) != 6) {
        return false;
    }
    for (int i = 0; i < 6; ++i) {
        out[i] = static_cast<uint8_t>(b[i]);
    }
    return true;
}

static int find_rfcomm_channel(const std::string& mac) {
    std::string cmd = "sdptool browse " + mac + " 2>/dev/null";
    FILE* pipe = popen(cmd.c_str(), "r");
    if (!pipe) {
        return -1;
    }

    char buf[512];
    bool in_target_service = false;
    int channel = -1;

    while (std::fgets(buf, sizeof(buf), pipe)) {
        std::string line(buf);
        if (line.rfind("Service Name:", 0) == 0) {
            in_target_service = (line.find("FridayBridge") != std::string::npos);
        } else if (line.find("7f2d6c10-9a3b-4c5e-8d1a-3b4c5d6e7f80") != std::string::npos) {
            in_target_service = true;
        } else if (in_target_service) {
            auto pos = line.find("Channel:");
            if (pos != std::string::npos) {
                channel = std::atoi(line.c_str() + pos + 8);
                break;
            }
        }
    }

    pclose(pipe);
    return channel;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: watchcord-ping <PHONE_BT_MAC> [channel]\n";
        return 1;
    }

    std::string mac = argv[1];
    uint8_t bdaddr[6];
    if (!parse_bdaddr(mac, bdaddr)) {
        std::cerr << "Invalid Bluetooth MAC: " << mac << "\n";
        return 1;
    }

    int channel = (argc >= 3) ? std::atoi(argv[2]) : find_rfcomm_channel(mac);
    if (channel <= 0) {
        std::cerr << "Could not find FridayBridge RFCOMM channel via SDP on " << mac << "\n";
        return 1;
    }

    std::cout << "Connecting to " << mac << " on RFCOMM channel " << channel << "...\n";

    int fd = socket(AF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM);
    if (fd < 0) {
        std::cerr << "socket() failed: " << std::strerror(errno) << "\n";
        return 1;
    }

    sockaddr_rc addr{};
    addr.rc_family = AF_BLUETOOTH;
    std::memcpy(addr.rc_bdaddr, bdaddr, 6);
    addr.rc_channel = static_cast<uint8_t>(channel);

    if (connect(fd, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) < 0) {
        std::cerr << "connect() failed: " << std::strerror(errno) << "\n";
        close(fd);
        return 1;
    }

    const char* msg = "PING\n";
    if (write(fd, msg, std::strlen(msg)) < 0) {
        std::cerr << "write() failed: " << std::strerror(errno) << "\n";
        close(fd);
        return 1;
    }

    char reply[256] = {};
    ssize_t n = read(fd, reply, sizeof(reply) - 1);
    if (n > 0) {
        std::cout << "Reply from phone: " << reply;
    } else {
        std::cerr << "No reply (read returned " << n << ")\n";
    }

    close(fd);
    return 0;
}
