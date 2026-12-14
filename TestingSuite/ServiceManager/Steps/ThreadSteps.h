#pragma once

// Reusable wrappers over the AntiCheat AntiDbg threading helpers (AntiCheatLib).
namespace Steps { namespace Thread
{
	bool RunThreadCompletes();   // RunThreadEx runs a body to completion
	bool HiddenThreadFlagSet();  // RunHideThreadDebugger sets ThreadHideFromDebugger
}}
