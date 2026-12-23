#pragma once
#include <Windows.h>
#include <vector>
#include <array>
// SERVER 2 CLIENT
namespace S2C
{
	struct Envelope
	{
		UINT8  version;
		UINT64 session;
		std::array<BYTE, 24> nonce; 
		std::vector<BYTE>    sealed; 
	};

	struct ResponsePayload
	{
		UINT16           step;
		UINT64           nonce;
		std::vector<BYTE> body;	
	};

}

// CLIENT 2 SERVER
namespace C2S
{
	struct ReceivePayload
	{
		UINT64 hash;
		std::vector<BYTE> body;
	};
}