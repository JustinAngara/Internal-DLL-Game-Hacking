#pragma once
#include <string>
// C->S (non encrypted)
struct CDT 
{
	std::uint64_t UUID{};
	std::string   HWID{};

};


// S->C (encrypted)
struct CDT_Response
{
	std::uint64_t hash;
	std::string   pyaload;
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