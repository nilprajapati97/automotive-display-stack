CFLAGS = -std=c11 -Wall -Wextra -Werror -I/usr/include/libdrm -I/usr/include/drm
.PHONY: test clean
test: composition connectors
	./composition
	python3 timing.py frames.csv
	python3 -c 'from timing import intervals; assert intervals([0,4,7,33]) == [4,3,26]'
	! python3 -c 'from timing import intervals; intervals([0,4,3,33])' 2>/dev/null
	! ./connectors /dev/null
clean:
	rm -f composition connectors
