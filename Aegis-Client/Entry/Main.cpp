#include <iostream>
#include "../Network/Network.h"

int main()
{
	ClientNetwork cn{};

	C2S::STDPayload payload{};
	std::string data{ "hi this is a test" };
	payload.hash = 12305ULL;                     
	payload.body = C2S::SDK::StrToBody(data);          

	cn.sendPayload(payload, "/test");
}