#pragma once
#include <string>
#include <cstdint>
// C->S (non encrypted)
struct CDT 
{
	std::uint64_t UUID{};
	std::string   HWID{};

};

class ClientDataToken
{
public:
	ClientDataToken() = delete;

	ClientDataToken(CDT cdt)
		: m_token(cdt) { }
private:
	CDT m_token;
	void Populate();
	
};