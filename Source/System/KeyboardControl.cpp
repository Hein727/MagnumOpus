#include <Windows.h>
#include "KeyboardControl.h"

void KeyBoardControl::Update(float deltaTime)
{
	prev = cur;
	for(int vk = 0; vk < 256; ++vk)
	{
		cur[vk] = (::GetAsyncKeyState(vk) & 0x8000) != 0;
	}
}