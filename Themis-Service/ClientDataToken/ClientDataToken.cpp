#include "ClientDataToken.h"
#include "../Network/Payload.h"

void ClientDataTokenService::populate()
{
	S2C::ResponsePayload rp{};
	const BYTE* uuidBytes = reinterpret_cast<const BYTE*>(&m_token.UUID);
	rp.body.assign(uuidBytes, uuidBytes + sizeof(m_token.UUID));
	rp.body.insert(rp.body.end(), m_token.HWID.begin(), m_token.HWID.end());
} 