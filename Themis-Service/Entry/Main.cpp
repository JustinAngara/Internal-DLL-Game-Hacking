#include "../Network/Network.h"
#include "../Service/Service.h"
int main()
{
	Service s { "test service" };
	s.startService();
}