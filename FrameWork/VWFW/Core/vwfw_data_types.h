#pragma once

//#include <ThirdParty/glm-1.0.1/glm/glm.hpp>
#include <glm/glm.hpp>
//# include "glm/gtc/matrix_transform.hpp"
//# include "glm/gtx/transform.hpp"
//# include "glm/gtx/quaternion.hpp"
//# include "glm//gtx/matrix_decompose.hpp"

#include "imgui_docking/misc/cpp/imgui_stdlib.h"// To enable editing of strings with updating of string length 

#include <FrameWork/AFW/ImGUI/ImGuiEx/imgui_custom.h>

#include <FrameWork/AFW/Common/afw_definitions.h>

enum class shader_category_type_enum { undefined, point_cloud, geometry, mesh, lines, compute }; // Add more as required
enum class shader_file_type_enum     { undefined, vertex_shader, geometry_shader, pixel_shader, compute_shader };

enum class grid_value_data_type_enum { Boolean, Float, Integer, Double, nan };
#define IM_CLAMP(V, MN, MX)     ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))

#define CATEGORY_TYPE_ID_SCENE_MANDATORY_OBJECT 1000
#define CATEGORY_TYPE_ID_SCENE_MESH_OBJECT      1010

//#define INVALID_ID   -1

//#define ID_DATA_TYPE int

#define COMPONENT_ENTITY_ID_DATA_TYPE int
#define OBJECT_ENTITY_ID_DATA_TYPE    int
#define FUNCTION_ENTITY_ID_DATA_TYPE  int
#define OPERATOR_ENTITY_ID_DATA_TYPE  int

// -------- C++ data types ----------
#define DATA_TYPE_CHAR_INT  signed char
#define DATA_TYPE_UCHAR_INT unsigned char

#define DATA_TYPE_SHORT_INT  short int
#define DATA_TYPE_USHORT_INT unsigned short int
#define DATA_TYPE_INT        int
#define DATA_TYPE_UINT       unsigned int
#define DATA_TYPE_L_INT		 long int
#define DATA_TYPE_LL_INT	 long long int
#define DATA_TYPE_UL_INT	 unsigned long int
#define DATA_TYPE_ULL_INT	 unsigned long long int

#define DATA_TYPE_FLOAT		float
#define DATA_TYPE_DOUBLE	double

#define DATA_TYPE_STRING	std::string
#define DATA_TYPE_BOOL 		bool

#define DATA_TYPE_WCHAR		wchar_t
#define DATA_TYPE_CHAR16	char16_t
#define DATA_TYPE_CHAR32	char32_t
#define DATA_TYPE_CHAR8		char8_t

// vvvvv glm data types vvvvvvvv

#define DATA_TYPE_VEC2  glm::vec2
#define DATA_TYPE_VEC3  glm::vec3
#define DATA_TYPE_VEC4  glm::vec4

#define DATA_TYPE_DVEC2  glm::dvec2
#define DATA_TYPE_DVEC3  glm::dvec3
#define DATA_TYPE_DVEC4  glm::dvec4

#define DATA_TYPE_IVEC2  glm::ivec2
#define DATA_TYPE_IVEC3  glm::ivec3
#define DATA_TYPE_IVEC4  glm::ivec4

#define DATA_TYPE_UVEC2  glm::uvec2
#define DATA_TYPE_UVEC3  glm::uvec3
#define DATA_TYPE_UVEC4  glm::uvec4

#define DATA_TYPE_BVEC2  glm::bvec2
#define DATA_TYPE_BVEC3  glm::bvec3
#define DATA_TYPE_BVEC4  glm::bvec4

#define DATA_TYPE_MAT3  glm::mat3
#define DATA_TYPE_MAT4  glm::mat4

#define DATA_TYPE_QUAT   glm::quat  

#define DATA_TYPE_STRING  std::string

// -------- C++ data types ----------
#define DATA_TYPE_ID_CHAR_INT	10
#define DATA_TYPE_ID_UCHAR_INT	11

#define DATA_TYPE_ID_SHORT_INT	12
#define DATA_TYPE_ID_USHORT_INT 13
#define DATA_TYPE_ID_INT		14
#define DATA_TYPE_ID_UINT		15
#define DATA_TYPE_ID_L_INT		16
#define DATA_TYPE_ID_LL_INT		17
#define DATA_TYPE_ID_UL_INT		18
#define DATA_TYPE_ID_ULL_IN		19

#define DATA_TYPE_ID_FLOAT		20
#define DATA_TYPE_ID_DOUBLE		21

#define DATA_TYPE_ID_STRING		22
#define DATA_TYPE_ID_BOOL		23

#define DATA_TYPE_ID_WCHAR		24
#define DATA_TYPE_ID_CHAR16		25
#define DATA_TYPE_ID_CHAR32		26
#define DATA_TYPE_ID_CHAR8		27

// vvvvv glm data types vvvvvvvv

#define DATA_TYPE_ID_VEC2		30
#define DATA_TYPE_ID_VEC3		31
#define DATA_TYPE_ID_VEC4		32

#define DATA_TYPE_ID_DVEC2		33
#define DATA_TYPE_ID_DVEC3		34
#define DATA_TYPE_ID_DVEC4		35

#define DATA_TYPE_ID_IVEC2		36
#define DATA_TYPE_ID_IVEC3		37
#define DATA_TYPE_ID_IVEC4		38

#define DATA_TYPE_ID_UVEC2		39
#define DATA_TYPE_ID_UVEC3		40
#define DATA_TYPE_ID_UVEC4		41

#define DATA_TYPE_ID_BVEC2		42
#define DATA_TYPE_ID_BVEC3		43
#define DATA_TYPE_ID_BVEC4		44

#define DATA_TYPE_ID_MAT3		45
#define DATA_TYPE_ID_MAT4		46

#define DATA_TYPE_ID_QUAT		47

