#define MODULE_NAME "event_context_manager"

#include <dmsdk/sdk.h>

static int get_context(lua_State* L) {
	DM_LUA_STACK_CHECK(L, 1); // Expect for one return value

	if (!dmScript::IsInstanceValid(L)) { // Check if current script instance is valid
		dmLogError("Script instance is not set");
		return DM_LUA_ERROR("Script instance is not set");
	}

	dmScript::GetInstance(L); // Add current_instance to stack

	return 1;
}

static int set_context(lua_State* L) {
	// Stack: { new_instance }
	DM_LUA_STACK_CHECK(L, 0);

	luaL_checktype(L, 1, LUA_TUSERDATA);
	dmScript::SetInstance(L); // Stack: {}
	lua_pushboolean(L, dmScript::IsInstanceValid(L));

	return 1;
}

static int log_error(lua_State* L) {
	DM_LUA_STACK_CHECK(L, 0); // No return values

	const char* message = luaL_checkstring(L, 1);
	dmLogError("%s", message);

	return 0;
}

// Functions exposed to Lua
static const luaL_reg Module_methods[] = {
	{"get", get_context},
	{"set", set_context},
	{"log_error", log_error},
	{0, 0}
};

static void LuaInit(lua_State* L) {
	int top = lua_gettop(L);

	luaL_register(L, MODULE_NAME, Module_methods);
	lua_pop(L, 1);

	assert(top == lua_gettop(L));
}

static dmExtension::Result Initialize(dmExtension::Params* params) {
	LuaInit(params->m_L);
	return dmExtension::RESULT_OK;
}

#ifdef DM_DECLARE_EXTENSION_3 // Defold 1.14.2+
static dmExtension::Result RegisterEventCM(dmExtension::HExtension extension) {
	dmExtension::SetInitializeFn(extension, Initialize);
	return dmExtension::RESULT_OK;
}

DM_DECLARE_EXTENSION(EventCM, RegisterEventCM, 0);
#else
DM_DECLARE_EXTENSION(EventCM, "EventCM", 0, 0, Initialize, 0, 0, 0);
#endif
