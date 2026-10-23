#pragma once
#include <array>

class KeyBoardControl
{
public:
	KeyBoardControl() = default;
	~KeyBoardControl() = default;

	void Update(float deltaTime);
	bool IsKeyDown(int keyCode) { return cur[keyCode]; }
	bool IsKeyPressed(int keyCode) { return cur[keyCode] && !prev[keyCode]; }
	bool IsKeyReleased(int keyCode) { return !cur[keyCode] && prev[keyCode]; }

private:

	std::array<bool, 256> cur{};
	std::array<bool, 256> prev{};
};
