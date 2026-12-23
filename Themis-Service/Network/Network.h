#pragma once



class Network
{
public:
	void StartServer();
private:
	std::string m_ipaddr{};
	uint16_t    port{};

}
