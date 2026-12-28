#include <iostream>
#include "../Network/Network.h"

int main()
{
	std::cout << "this is test from aegis\n";
	ClientNetwork cn{};
	cn.sendPayload();
}