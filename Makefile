all:
	gcc main.c circle.c draw.c -o main  -lSDL2 -lSDL2_gfx -lm -mavx
	./main
	rm main
