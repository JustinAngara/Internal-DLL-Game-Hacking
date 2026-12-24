#include "ClientDataToken.h"
#include "../../Network/Payload.h"

void ClientDataToken::Populate()
{
	S2C::ResponsePayload rp{};
	// TODO: real serialization of the token into the payload body.
	// pack the fixed-width UUID followed by the HWID bytes
	const BYTE* uuidBytes = reinterpret_cast<const BYTE*>(&m_token.UUID);
	rp.body.assign(uuidBytes, uuidBytes + sizeof(m_token.UUID));
	rp.body.insert(rp.body.end(), m_token.HWID.begin(), m_token.HWID.end());
} 