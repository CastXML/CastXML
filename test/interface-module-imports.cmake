cmake_minimum_required(VERSION 3.10)

function(check_command)
  execute_process(COMMAND ${ARGN} RESULT_VARIABLE result ERROR_VARIABLE errors)
  if(NOT result EQUAL 0)
    message(FATAL_ERROR "Command failed (${result}): ${ARGN}\n${errors}")
  endif()
endfunction()

file(MAKE_DIRECTORY "${work}")
file(WRITE "${work}/base.cppm"
     "export module base.core;\nexport int entry();\n")
file(WRITE "${work}/local.cppm"
     "export module facade:local;\nexport int local();\n")
check_command("${compiler}" -std=c++20 --precompile "${work}/base.cppm"
              -o "${work}/base.pcm")
check_command("${compiler}" -std=c++20 --precompile "${work}/local.cppm"
              -o "${work}/local.pcm")
set(deps "-fmodule-file=base.core=${work}/base.pcm"
         "-fmodule-file=facade:local=${work}/local.pcm")

foreach(reexport IN ITEMS TRUE FALSE)
  if(reexport)
    set(keyword "export ")
    set(exported " exported=\"1\"")
  else()
    set(keyword "")
    set(exported "")
  endif()
  file(WRITE "${work}/facade.cppm"
    "export module facade;\n#define NAME core\n${keyword}import base.NAME;\nexport import :local;\nexport int anchor();\n")
  check_command("${castxml}" --castxml-output=1 --castxml-source-contracts=1
    --castxml-start anchor -std=c++20 ${deps} "${work}/facade.cppm"
    -o "${work}/facade.xml")
  file(READ "${work}/facade.xml" xml)
  foreach(line IN ITEMS
      "<ModuleUnit name=\"facade\" kind=\"interface\"/>"
      "<ModuleImport target=\"base.core\" module=\"facade\" kind=\"named\"${exported} location="
      "<ModuleImport target=\"facade:local\" module=\"facade\" kind=\"partition\" exported=\"1\" location=")
    string(FIND "${xml}" "${line}" match)
    if(match EQUAL -1)
      message(FATAL_ERROR "Missing ${line}\n${xml}")
    endif()
  endforeach()

  check_command("${compiler}" -std=c++20 ${deps} --precompile
    "${work}/facade.cppm" -o "${work}/facade.pcm")
  file(WRITE "${work}/client.cpp" "import facade;\nint use() { return entry() + local(); }\n")
  execute_process(COMMAND "${compiler}" -std=c++20 ${deps}
    "-fmodule-file=facade=${work}/facade.pcm" -fsyntax-only "${work}/client.cpp"
    RESULT_VARIABLE client_result ERROR_VARIABLE errors)
  if(reexport AND NOT client_result EQUAL 0)
    message(FATAL_ERROR "Client could not use the re-export: ${errors}")
  elseif(NOT reexport AND (client_result EQUAL 0 OR NOT errors MATCHES "entry"))
    message(FATAL_ERROR "Client did not report missing visibility for entry: ${errors}")
  endif()
endforeach()
