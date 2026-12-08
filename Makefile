CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

filters: T1/T1.c
	$(CC) $(CFLAGS) -o filters T1/T1.c

# Runs every filter on the sample image and checks each output is a P3 image
test: filters
	cd T1 && for option in 1 2 3 4 5 6; do printf "golden.ppm\n$$option\n" | ../filters > /dev/null; done
	cd T1 && for prefix in grayscale negative xray sepia rotated90 rotated180; do \
		head -1 $${prefix}_golden.ppm | grep -q P3 || { echo "bad or missing $${prefix}_golden.ppm"; exit 1; }; \
	done
	@echo "all 6 filters produced a valid P3 image"

clean:
	rm -f filters T1/*_golden.ppm

.PHONY: test clean
