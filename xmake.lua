set_project("tul")
set_languages("cxx17")

add_rules("mode.debug", "mode.release")

target("tul")
    set_kind("static")

    add_files(
        "src/CliOps.cpp",
        "src/ErrorOps.cpp",
        "src/FileOps.cpp",
        "src/StringOps.cpp",
        "src/Config/INIOps.cpp"
    )

    add_headerfiles("include/(**.hpp)")

    add_includedirs("include", {public = true})
