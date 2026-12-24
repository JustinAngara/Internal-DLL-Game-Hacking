#include "ClientDataToken.h"
#include "../../Network/Payload.h"

void ClientDataToken::Populate()
{
	S2C::ResponsePayload rp{};
	rp.body = reinterpret_cast<std::vector<BYTE>>(m_token);
}