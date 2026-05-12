-- set minimum xmake version
set_xmakever("2.8.2")

-- includes
includes("lib/commonlibsse")

-- set project
set_project("styyx-ezir")
set_version("1.0.0")
set_license("GPL-3.0")

-- set defaults
set_languages("c++23")
set_warnings("allextra")

-- add rules
add_rules("mode.debug", "mode.releasedbg")
add_rules("plugin.vsxmake.autoupdate")

-- set policies
set_policy("package.requires_lock", true)

-- set configs
set_config("skyrim_ae", true)
set_config("commonlib_toml", true)


-- targets
target("styyx-ezir")
    -- add dependencies to target
    add_deps("commonlibsse")
    add_deps("commonlib-shared")

    -- add commonlibsse plugin
    add_rules("commonlibsse.plugin", {
        name = "styyx-ezir",
        author = "styyx",
    })

    -- add src files
    add_files("src/**.cpp")
    add_headerfiles("src/**.h")
    add_includedirs("src")
    set_pcxxheader("src/pch.h")
    add_extrafiles("release/**.toml")
