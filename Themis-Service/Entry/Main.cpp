#include "../Network/Network.h"
#include "../Service/Service.h"
int main()
{
	Service s { "test service" };
	s.startService();
	
	std::cout << "press enter to stop\n";
	std::cin.get();
}