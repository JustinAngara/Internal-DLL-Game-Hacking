#include "LoggerSteps.h"
#include "../../../AntiCheatTester/SDK/Utils/Logger/Logger.h"

bool Steps::Log::RegisterThenGet(const std::string& name)
{
	Logger::RegisterBucket(name);
	return Logger::GetInstanceOfBucket(name) != nullptr;
}

bool Steps::Log::UnknownIsNull(const std::string& name)
{
	return Logger::GetInstanceOfBucket(name) == nullptr;
}

bool Steps::Log::RegisterIsIdempotent(const std::string& name)
{
	Logger::RegisterBucket(name);
	LogBucket* a = Logger::GetInstanceOfBucket(name);
	Logger::RegisterBucket(name);
	return a && a == Logger::GetInstanceOfBucket(name);
}

bool Steps::Log::ReadyFlagRoundTrip(const std::string& name)
{
	Logger::RegisterBucket(name);
	LogBucket* b = Logger::GetInstanceOfBucket(name);
	if (!b || b->isReadyToPublish()) return false;
	b->setReadyToPublish(true);
	return b->isReadyToPublish();
}
