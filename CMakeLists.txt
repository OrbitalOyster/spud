cmake_minimum_required(VERSION 4.00)

# Basic info
project(spud)
add_executable(${PROJECT_NAME})

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Headers
include_directories(include)

# Sources
target_sources(${PROJECT_NAME} PRIVATE
		src/core/camera.c
		src/core/device.c
		src/core/pipeline.c
		src/core/pipeline_2d.c
		src/core/render_pass.c
		src/core/sampler.c
		src/core/shader.c
		src/core/sprite.c
		src/core/texture.c
		src/core/transfer_buffer.c
		src/geometry/mesh.c
		src/geometry/test_crate.c
		src/gui/container.c
		src/gui/font.c
		src/gui/label.c
		src/main.c
)

target_compile_options(${PROJECT_NAME} PRIVATE
		-Wall
		-Wextra
		-Wpedantic
		-Wconversion
		-Wsign-conversion
		-Wshadow
)

# Optional toggle for clang-tidy
option(ENABLE_CLANG_TIDY "Enable clang-tidy static analysis" OFF)

if(ENABLE_CLANG_TIDY)
	find_program(CLANG_TIDY_EXE NAMES "clang-tidy")
	if(CLANG_TIDY_EXE)
		set(CLANG_TIDY_CMD
												"${CLANG_TIDY_EXE}"
												"--extra-arg=-std=c23"
								)
		set_target_properties(${PROJECT_NAME} PROPERTIES
												C_CLANG_TIDY "${CLANG_TIDY_CMD}"
								)
	else()
		message(WARNING "ENABLE_CLANG_TIDY is ON, but clang-tidy was not found.")
	endif()
endif()

# Dependencies
include(FetchContent)

# libyaml
FetchContent_Declare(
		libyaml
		GIT_REPOSITORY https://github.com/yaml/libyaml
		GIT_TAG master
)
FetchContent_MakeAvailable(libyaml)

# cglm
FetchContent_Declare(
		cglm
		GIT_REPOSITORY https://github.com/recp/cglm
		GIT_TAG master
)
FetchContent_MakeAvailable(cglm)

# SDL
FetchContent_Declare(
				SDL3
				GIT_REPOSITORY https://github.com/libsdl-org/SDL
				GIT_TAG main
				GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3)

# SDL image
FetchContent_Declare(
				SDL3_image
				GIT_REPOSITORY https://github.com/libsdl-org/SDL_image
				GIT_TAG main
				GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3_image)

# SDL ttf
FetchContent_Declare(
				SDL3_ttf
				GIT_REPOSITORY https://github.com/libsdl-org/SDL_ttf
				GIT_TAG main
				GIT_SHALLOW TRUE
)
FetchContent_MakeAvailable(SDL3_ttf)

# Create output directory
file(MAKE_DIRECTORY build)

# Link libraries
target_link_libraries(
		${PROJECT_NAME} PRIVATE
		yaml
		cglm
		SDL3::SDL3-static
		SDL3_image::SDL3_image-static
		SDL3_ttf::SDL3_ttf-static
)
