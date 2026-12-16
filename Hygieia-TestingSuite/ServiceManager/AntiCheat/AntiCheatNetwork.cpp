#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <winsock2.h>
#include <ws2tcpip.h>

#include "../../../Argus-AntiCheat/SERVER/ServerToClient/Server.h"
#include "AntiCheatHandler.h"
#include <thread>
#include <chrono>

static ServerToClient* g_server = nullptr;

// starts the listener once. Listen() has no stop, so the instance is leaked on purpose
// and the detached thread dies with the process.
static bool EnsureServer()
{
	if (!g_server)
	{
		g_server = new ServerToClient();
		std::thread([] { g_server->Listen(); }).detach();
	}

	httplib::Client cli("127.0.0.1", 8080);
	cli.set_connection_timeout(0, 200000);
	for (int i = 0; i < 20; ++i)
	{
		if (cli.Get("/")) return true;   // any HTTP answer, even 404, means it is up
		std::this_thread::sleep_for(std::chrono::milliseconds(100));
	}
	return false;
}

bool ACHandler::ServerAcceptsValidJson()
{
	if (!EnsureServer()) return false;
	httplib::Client cli("127.0.0.1", 8080);
	auto r = cli.Post("/", R"({"PlayerUUID":1,"DetectionFlag":2,"HWID":3})", "application/json");
	return r && r->status == PAYLOAD_SENT;
}

bool ACHandler::ServerRejectsMalformedJson()
{
	if (!EnsureServer()) return false;
	httplib::Client cli("127.0.0.1", 8080);
	auto r = cli.Post("/", "{this is not json", "application/json");
	return r && r->status == PAYLOAD_MALFORMED;
}