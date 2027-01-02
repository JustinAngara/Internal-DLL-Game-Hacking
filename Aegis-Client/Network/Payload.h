#pragma once
#include <Windows.h>
#include <vector>
#include <array>
// SERVER 2 CLIENT
namespace S2C
{
	struct Envelope
	{
		UINT8                version;
		UINT64               session;
		std::vector<BYTE>    sealed; 
		std::array<BYTE, 24> nonce; 
	};

	struct ResponsePayload
	{
		UINT16            step;
		UINT64            nonce;
		std::vector<BYTE> body;	
	};

}

// CLIENT 2 SERVER
namespace C2S
{
	struct STDPayload
	{
		UINT64 hash;
		std::vector<BYTE> body;
	};

	namespace SDK
	{

		inline std::vector<BYTE> StrToBody(const std::string& s)
		{
			std::vector<BYTE> ret;
			for (const auto& e : s)
			{
				ret.push_back(e);
			}
			return ret;
		}
	}

}


