#include <iostream>
#include "../Network/Network.h"

int main()
{
	ClientNetwork cn{};

	C2S::STDPayload payload{};
	payload.hash = 12305ULL;                     
	payload.body = { 'h', 'i' };          

	cn.sendPayload(payload, "/test");
}