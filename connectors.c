/* Read-only Linux DRM UAPI inventory. No modesets or connector probes. */
#include <drm.h>
#include <drm_mode.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdint.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    const char *path = argc == 2 ? argv[1] : "/dev/dri/card0";
    int fd = open(path, O_RDONLY);
    if (fd < 0) { perror(path); return 1; }
    uint32_t ids[128];
    struct drm_mode_card_res r = {
        .connector_id_ptr = (uintptr_t)ids,
        .count_connectors = sizeof(ids) / sizeof(ids[0])
    };
    if (ioctl(fd, DRM_IOCTL_MODE_GETRESOURCES, &r) < 0) {
        perror("GETRESOURCES");
        close(fd);
        return 1;
    }
    if (r.count_connectors > sizeof(ids) / sizeof(ids[0])) {
        fputs("Connector list exceeds sample limit\n", stderr);
        close(fd);
        return 1;
    }
    printf("Connectors: %u\n", r.count_connectors);
    int errors = 0;
    for (uint32_t i = 0; i < r.count_connectors; ++i) {
        struct drm_mode_modeinfo first = {0};
        struct drm_mode_get_connector c = {
            .connector_id = ids[i],
            .count_modes = 1,
            .modes_ptr = (uintptr_t)&first
        };
        if (ioctl(fd, DRM_IOCTL_MODE_GETCONNECTOR, &c) < 0) {
            perror("GETCONNECTOR");
            errors = 1;
            continue;
        }
        printf("id=%u type=%u status=%s modes=%u\n", ids[i], c.connector_type,
               c.connection == 1 ? "connected" :
               c.connection == 2 ? "disconnected" : "unknown", c.count_modes);
    }
    close(fd);
    return errors;
}
