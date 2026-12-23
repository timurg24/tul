-- SPDX-License-Identifier: BSD-3-Clause
-- Copyright (C) 2026 Timur Gabdrakhmanov

set_project("tul")
set_languages("cxx17")

target("tul")
    set_kind("headeronly")
    add_headerfiles("include/(tul/**.hpp)")
    add_includedirs("include", {public = true})