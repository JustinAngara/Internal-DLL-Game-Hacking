#pragma once
#include <string>
#include <cstdint>
#include "../Network/Network.h"
// C->S (non encrypted)
struct CDT 
{
	std::uint64_t UUID{};
	std::string   HWID{};

};

class ClientDataTokenService : public Network
{
public:
	ClientDataTokenService() = delete;

	ClientDataTokenService(const CDT& cdt)
		: m_token(cdt) { }
private:
	CDT m_token;
	void populate();
	void generateToken();
	
};