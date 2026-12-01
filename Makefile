all:
	cmake -S . -B build && cmake --build build
upload:
	cmake --build build --target deploy
