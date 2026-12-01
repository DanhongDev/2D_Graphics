# Shader-Uniform: Wiki & OpenGL API

> **범위:** GLSL Shader 컴파일, Shader Program 링크, Uniform 값 관리 및 DSA 스타일 설정.  
> **관련 예제:** [Shader-Uniform Legacy vs DSA](../examples/Shader-Uniform_Legacy-vs-DSA.md)

## 1. 개요

GLSL(OpenGL Shading Language)은 OpenGL의 Shader를 작성하기 위한 언어이다.

- **Vertex Shader**: 정점의 위치를 변환하고 다음 단계로 필요한 데이터를 전달한다.
- **Fragment Shader**: 보간된 데이터를 이용하여 Fragment의 출력 색상을 계산한다.
- **Uniform**: C++ 프로그램에서 Shader Program으로 전달하는 공통 입력 데이터이다.

> [!NOTE]
> 본 문서는 OpenGL 4.5 / GLSL 4.50 Core Profile과 열벡터(Column Vector) 방식의 행렬 연산을 기준으로 한다.

## 2. GLSL 최소 예시

### 2.1. Vertex Shader (`scene.vert`)

```glsl
#version 450 core

layout(location = 0) in vec2 aPos;
layout(location = 1) in vec3 aColor;

layout(location = 0) out vec3 vColor;

uniform mat4 uMVP;

void main()
{
    gl_Position = uMVP * vec4(aPos, 0.0, 1.0);
    vColor = aColor;
}
```

| 요소 | 자료형 | 역할 |
| --- | --- | --- |
| `aPos` | `vec2` | 정점의 2D 위치 입력 |
| `aColor` | `vec3` | 정점의 RGB 색상 입력 |
| `uMVP` | `mat4` | 정점 위치를 변환하는 공통 행렬 |
| `gl_Position` | `vec4` | 변환된 Clip Space 위치 (내장 출력 변수) |
| `vColor` | `vec3` | 다음 Shader 단계로 전달할 정점 색상 |

### 2.2. Fragment Shader (`scene.frag`)

```glsl
#version 450 core

layout(location = 0) in vec3 vColor;
layout(location = 0) out vec4 FragColor;

uniform vec4 uColor;

void main()
{
    FragColor = vec4(vColor, 1.0) * uColor;
}
```

| 요소 | 자료형 | 역할 |
| --- | --- | --- |
| `vColor` | `vec3` | 정점 색상이 보간된 Fragment 입력 |
| `uColor` | `vec4` | Fragment 색상에 곱할 공통 RGBA 색상 |
| `FragColor` | `vec4` | Fragment Shader의 출력 색상 |

`vec4(vColor, 1.0)`은 RGB 색상에 Alpha 값 1.0을 추가한다. `uColor`와의 곱셈은 성분별로 수행된다.

> [!TIP]
> `uColor`를 `(1.0, 1.0, 1.0, 1.0)`으로 설정하면 보간된 정점 색상을 그대로 출력할 수 있다.

## 3. Vertex Attribute와 layout(location)

Vertex Shader의 입력 Location은 VAO에 설정한 Attribute Index와 대응한다.

| VAO Attribute Index | Vertex Shader 입력 | 구성 요소 |
| --- | --- | --- |
| 0 | `aPos` | x, y |
| 1 | `aColor` | r, g, b |

```cpp
struct Vertex
{
    float x, y;
    float r, g, b;
};
```

예를 들어 Legacy 방식에서는 VAO와 VBO가 바인딩된 상태에서 다음과 같이 설정한다.

```cpp
// <cstddef> 필요 (offsetof)
glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE,
                      sizeof(Vertex),
                      reinterpret_cast<const void*>(offsetof(Vertex, x)));
glEnableVertexAttribArray(0);

glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
                      sizeof(Vertex),
                      reinterpret_cast<const void*>(offsetof(Vertex, r)));
glEnableVertexAttribArray(1);
```

> [!NOTE]
> Location은 반드시 0부터 연속적으로 지정할 필요는 없다. 기존 예제처럼 8, 9를 사용할 수도 있다. 단, 지원되는 Attribute Index 범위 내에서 VAO 설정과 Vertex Shader 입력 Location이 일치해야 한다. 기존 예제의 `aVertexPosition`, `aVertexColor`는 각각 `aPos`, `aColor`와 동일한 역할을 한다.

### Shader 입력과 출력의 Location 구분

```glsl
layout(location = 0) in vec2 aPos;    // Vertex Attribute 입력
layout(location = 0) out vec3 vColor; // Shader 간 출력
```

두 Location은 서로 다른 인터페이스에 속하므로 같은 숫자를 사용해도 충돌하지 않는다.

- Vertex Shader 입력 Location: VAO의 Attribute Index와 대응한다.
- Vertex Shader 출력 Location: Fragment Shader 입력 Location과 대응한다.
- Fragment Shader 출력 Location: 색상 출력 슬롯에 대응한다.
- Uniform Location: Shader Program 내 Uniform의 위치이며 위 Location들과 별개이다.

위 예시는 Shader 간 입출력 Location을 명시하였다. Location을 명시하지 않는 일반적인 단일 Program 링크 방식에서는 이름과 자료형 등 인터페이스가 호환되어야 한다.

## 4. Uniform과 변환 행렬

### 4.1. Uniform 기본 개념

Uniform은 CPU 애플리케이션에서 GPU의 Shader Program으로 공통 데이터를 전달하기 위한 전역 입력 변수이다.

- 하나의 Draw Call 동안 해당 Uniform을 사용하는 Shader의 여러 Vertex 및 Fragment 호출에서 동일한 값을 공유한다.
- Shader 내부에서는 읽기 전용(Read-only)이며, CPU에서 Draw Call 사이에 값을 변경할 수 있다.
- Uniform 값은 Shader Program에 저장되며, 서로 다른 Program은 별도의 Uniform 상태를 가진다.
- 대표적인 예: Model/View/Projection Matrix, 공통 색상, 조명 매개변수, 텍스처 샘플러(`sampler2D`).

#### Uniform vs Attribute

| 구분 | Uniform | Vertex Attribute |
| --- | --- | --- |
| 역할 | Draw Call 내 공통 입력 | 정점별 개별 입력 |
| Shader에서의 접근 | 읽기 전용 | Vertex Shader의 입력 (`in`) |
| 예시 | 변환 행렬, 조명, 공통 색상, 샘플러 | 위치, 법선, UV, 색상 |
| 설정 API | `glUniform*`, `glProgramUniform*` | `glVertexAttribPointer`, `glEnableVertexAttribArray` 등 |
| DSA 설정 API | `glProgramUniform*` | `glVertexArrayAttribFormat`, `glVertexArrayAttribBinding`, `glEnableVertexArrayAttrib` 등 |

Attribute의 데이터는 일반적으로 VBO에 저장하고 VAO에서 데이터 형식 및 연결 관계를 설정한다. `glEnableVertexArrayAttrib()`은 Attribute를 활성화하는 함수이며, 데이터 형식 자체는 `glVertexArrayAttribFormat()` 등으로 지정한다.

> [!NOTE]
> Uniform은 모든 Shader Program에서 공유하는 전역 변수가 아니다. 텍스처 샘플러 Uniform의 값은 이미지 데이터 자체가 아니라 참조할 Texture Image Unit의 번호이다. Attribute와 보간 변수의 차이는 5절에서 확인할 수 있다.

### 4.2. uMVP (Model-View-Projection Matrix)

`uniform mat4 uMVP`는 하나의 Draw Call에서 정점들에 공통으로 적용할 변환 행렬이다.

```glsl
gl_Position = uMVP * vec4(aPos, 0.0, 1.0);
```

2D 위치 `(x, y)`를 동차 좌표 `(x, y, 0, 1)`로 확장하여 4×4 행렬과 곱한다.

$$
MVP = P \cdot V \cdot M
$$

$$
M = T \cdot R \cdot S
$$

- `M`: Model Matrix (Model → World)
- `V`: View Matrix (World → Camera)
- `P`: Projection Matrix (Camera → Clip)

열벡터 기준으로 오른쪽 행렬부터 적용한다. 따라서 Model 변환은 Scale → Rotation → Translation 순서로 적용된다.

> [!NOTE]
> 기존 예제의 `transform_mat`은 일반적인 변환 행렬의 이름이다. Model, View, Projection을 모두 결합한 경우에 `uMVP`라는 명칭이 적절하다. Model 변환만 실습한다면 View와 Projection을 항등행렬로 설정할 수 있다.

### 4.3. C++에서 행렬 생성하기 (GLM)

```cpp
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

const glm::mat4 I(1.0f);

const glm::mat4 T = glm::translate(I, glm::vec3(0.2f, 0.1f, 0.0f));
const glm::mat4 R = glm::rotate(I, glm::radians(30.0f),
                                glm::vec3(0.0f, 0.0f, 1.0f));
const glm::mat4 S = glm::scale(I, glm::vec3(0.5f, 0.5f, 1.0f));

const glm::mat4 model = T * R * S;
const glm::mat4 view = I;
const glm::mat4 projection = I;
const glm::mat4 mvp = projection * view * model;
```

이 예시는 변환 자체를 확인하기 위해 View와 Projection을 항등행렬로 설정한다. 실제 카메라를 사용한다면 해당 View 및 Projection Matrix를 적용한다.

### 4.4. Orthographic Projection (직교 투영)

직교 투영(Orthographic Projection)은 투영선이 서로 평행한 투영 방식으로, 카메라로부터의 깊이에 따라 물체의 겉보기 크기가 달라지지 않는다.

- 카메라 좌표계에서 직사각형 영역과 깊이 범위를 지정하여 직육면체 형태의 View Volume을 정의한다.
- 이 영역을 Clip Space로 변환하며, 가시 영역 밖의 기하학은 Clipping 대상이 된다.
- 2D 게임에서는 카메라의 가시 영역을 정의할 때 유용하다.
- Modern OpenGL에서는 `glm::ortho()`로 Projection Matrix를 생성하고, Uniform을 통해 Shader에 전달한다.

#### glm::ortho

```cpp
// 개념적인 함수 시그니처 (float 사용 예)
glm::mat4 ortho(float left, float right,
                float bottom, float top,
                float zNear, float zFar);
```

| 인자 | 의미 |
| --- | --- |
| `left`, `right` | 카메라 공간의 좌우 경계 |
| `bottom`, `top` | 카메라 공간의 상하 경계 |
| `zNear`, `zFar` | 근거리 및 원거리 클리핑 평면을 정의하는 값 |

#### 2D 직교 투영 예시

```cpp
// 4.3절의 projection과 mvp 초기화를 대체하는 예시
const glm::mat4 projection = glm::ortho(
    0.0f, 800.0f,
    0.0f, 600.0f,
    -1.0f, 1.0f
);

const glm::mat4 mvp = projection * view * model;
```

이 예시는 카메라 공간에서 X축 0~800, Y축 0~600인 영역을 정의한다. 생성한 Projection Matrix는 기존 Model 및 View Matrix와 결합하여 `uMVP`로 전달할 수 있다.

$$
P_{clip} = P_{ortho} \cdot V \cdot M \cdot P_{model}
$$

> [!NOTE]
> `glm::ortho()`는 OpenGL API가 아니라 GLM 라이브러리의 함수이다. 위 예시는 기본 OpenGL 깊이 범위(NDC Z: -1~1)를 사용하는 GLM 설정을 가정한다. 직교 투영은 화면에 출력할 픽셀 영역을 지정하는 `glViewport()`와는 별개의 과정이다.

### 4.5. C++에서 Uniform 전달하기

Shader 컴파일 및 Program 링크가 성공했다고 가정한다. `program`은 링크된 Shader Program의 ID이다.

```cpp
glUseProgram(program);

GLint mvpLocation = glGetUniformLocation(program, "uMVP");
GLint colorLocation = glGetUniformLocation(program, "uColor");

if (mvpLocation != -1)
{
    glUniformMatrix4fv(mvpLocation, 1, GL_FALSE, glm::value_ptr(mvp));
}

if (colorLocation != -1)
{
    glUniform4f(colorLocation, 1.0f, 1.0f, 1.0f, 1.0f);
}
```

#### glUniformMatrix4fv

| 인자 | 의미 |
| --- | --- |
| `location` | Uniform Location |
| `count` | 전달할 행렬의 개수 |
| `transpose` | 행렬의 전치 여부 (`GL_FALSE`: 전치하지 않음) |
| `value` | 행렬 데이터의 주소 |

> [!WARNING]
> `glUniform*` 함수는 현재 활성화된 Shader Program에 값을 전달한다. `glUseProgram()`으로 올바른 Program을 활성화하고, 해당 Program의 Uniform Location을 사용해야 한다. Location이 `-1`이면 이름 오류 또는 비활성 Uniform 등을 확인한다. Program을 다시 링크하면 Location을 다시 조회해야 한다.

> [!TIP]
> DSA 방식의 `glProgramUniformMatrix4fv(program, mvpLocation, 1, GL_FALSE, glm::value_ptr(mvp))`를 사용하면 해당 Program을 활성화하지 않고도 Uniform을 설정할 수 있다. 실제 Draw Call에는 사용할 Shader Program이 설정되어 있어야 한다.

## 5. Shader 간 데이터 전달과 보간 (Interpolation)

Vertex Shader에서 다음과 같이 정점 색상을 출력한다.

```glsl
vColor = aColor;
```

Rasterization 과정에서 삼각형의 정점 색상이 보간되어 각 Fragment에 전달된다. 기본 보간 방식은 `smooth` (원근 보정 보간)이다.

Fragment Shader는 보간된 `vColor`에 공통 색상 `uColor`를 곱하여 출력한다.

```glsl
FragColor = vec4(vColor, 1.0) * uColor;
```

| 구분 | Attribute | Uniform | Shader 간 보간 변수 |
| --- | --- | --- | --- |
| 예시 | `aPos`, `aColor` | `uMVP`, `uColor` | `vColor` |
| 데이터 출처 | Vertex Data | C++ 프로그램 등 | Vertex Shader 출력 |
| 값의 변화 | 정점별로 다를 수 있음 | Draw Call 내에서 공통 | Fragment 위치에 따라 달라질 수 있음 |
| 보간 여부 | 입력 자체는 보간되지 않음 | 보간되지 않음 | 기본적으로 보간됨 |

## 6. 전체 데이터 흐름

```mermaid
flowchart TD
    A["VBO / VAO: Position, Color"] --> B["Vertex Shader"]
    U["Uniform: uMVP"] --> B
    B --> C["Primitive Assembly / Clipping / Viewport"]
    C --> D["Rasterization / Interpolation"]
    D --> E["Fragment Shader: vColor"]
    V["Uniform: uColor"] --> E
    E --> F["FragColor"]
    F --> G["Per-fragment Operations / Framebuffer"]
```

## 7. Step by Step — 변환 적용 실습

1. Vertex Shader와 Fragment Shader를 작성한다.
2. Shader를 컴파일하고 Shader Program에 링크한다.
3. 정점의 Position과 Color를 VBO에 저장하고 VAO의 Attribute를 설정한다. 필요하면 EBO를 설정한다.
4. 항등행렬, 이동행렬, 회전행렬, 스케일행렬을 생성하고 하나의 변환 행렬로 결합한다.
5. Shader Program을 활성화하고 `glGetUniformLocation()`으로 Uniform Location을 조회한다.
6. `glUniformMatrix4fv()`와 `glUniform4f()`로 행렬과 공통 색상을 전달한다.
7. VAO를 바인딩하고 `glDrawArrays()` 또는 `glDrawElements()`로 객체를 렌더링한다.
8. 이동, 회전, 스케일 값을 변경하면서 변환 결과를 확인한다.

```cpp
// VAO와 EBO가 구성된 사각형을 가정한다.
glUseProgram(program);
glBindVertexArray(vao);
glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, nullptr);
```

> [!WARNING]
> 위 C++ 코드는 전체 실행 프로그램이 아니라 핵심 동작을 설명하는 예시이다. OpenGL Context, 함수 로더, Shader 컴파일 및 링크, VAO/VBO/EBO 생성 등은 별도로 준비해야 한다. GLSL 버전은 실제 프로젝트가 지원하는 버전과 일치해야 한다.

## 8. 핵심 정리

- **Vertex Attribute**: 각 정점에 저장된 개별 입력 데이터.
- **Uniform**: Shader Program에 전달하는 공통 입력 데이터.
- **Vertex Shader**: 정점 위치 변환과 다음 단계로의 데이터 전달.
- **Interpolation**: 정점의 출력 데이터를 Fragment 위치에 맞게 보간.
- **Fragment Shader**: 보간 데이터와 Uniform 등을 이용해 출력 색상 계산.

Position은 화면의 어디에 그릴지를 결정하며, Color는 어떤 색으로 그릴지를 결정한다.

**공식 문서:** [Khronos OpenGL 4 Reference Pages](https://registry.khronos.org/OpenGL-Refpages/gl4/)


---

# API — 매개변수 및 주의사항 전체 기록

> `mesh.hpp`에 작성했던 원본 학습 주석을 함수 단위로 보존한 상세 참고 자료입니다. 위쪽의 요약 설명과 함께 사용하세요.

### 1. Shader 객체 및 Shader Program

```cpp
// [기본 개념]
```

```cpp
// Shader Object:
//   특정 Shader 단계의 GLSL 소스 코드 및 컴파일 결과를 관리하는 객체.
//   예: Vertex Shader, Fragment Shader.
```

```cpp
// Shader Program Object:
//   Shader 객체들을 Attach한 뒤 Link하여 구성하는 프로그램 객체.
//   링크된 실행 코드와 Uniform 값 등의 상태를 관리한다.
```

```cpp
// Shader 생성 과정:
//   1. GLSL 소스 코드 준비
//   2. glCreateShader()     -> Shader 객체 생성
//   3. glShaderSource()     -> GLSL 소스 저장
//   4. glCompileShader()    -> Shader 컴파일
//   5. glCreateProgram()    -> Program 객체 생성
//   6. glAttachShader()     -> Shader 객체 첨부
//   7. glLinkProgram()      -> Program 링크
//   8. glUseProgram()       -> Program 활성화
```

```cpp
// 주의:
//   Compile과 Link는 반드시 성공 여부를 확인해야 한다.
//   Attach는 연결할 Shader를 등록하는 과정이고,
//   Link는 실제로 Shader들을 연결하고 프로그램을 완성하는 과정이다.
```

#### `glCreateShader(GLenum type)`

```cpp
// glCreateShader(GLenum type)
```

```cpp
//   역할: 지정한 종류의 Shader 객체를 생성하고 Shader ID를 반환.
```

```cpp
//   type = 생성할 Shader의 종류.
//          GL_VERTEX_SHADER   : 정점 처리
//          GL_FRAGMENT_SHADER : Fragment 색상 등의 계산
//          GL_GEOMETRY_SHADER : Primitive 처리
//          GL_COMPUTE_SHADER  : 범용 GPU 계산
```

```cpp
//   반환값:
//     GLuint 형태의 Shader 객체 ID.
//     생성에 실패하면 0을 반환한다.
```

```cpp
//   주의:
//     Shader 객체만 생성하며 GLSL 소스 코드가 자동으로 저장되거나
//     컴파일되는 것은 아니다.
```

```cpp
// 예시:
//   GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
//   GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
```

#### `glShaderSource(`

```cpp
// glShaderSource(
//     GLuint shader,
//     GLsizei count,
//     const GLchar* const* string,
//     const GLint* length
// )
```

```cpp
//   역할: GLSL 소스 코드를 지정한 Shader 객체에 복사하여 저장.
```

```cpp
//   shader = GLSL 소스를 저장할 Shader 객체 ID.
```

```cpp
//   count  = 전달할 소스 문자열의 개수.
//            문자열 하나라면 1을 사용한다.
```

```cpp
//   string = 소스 문자열 포인터들을 담은 배열의 시작 주소.
//            문자열 하나만 전달하더라도 문자열 포인터의 주소가 필요하다.
```

```cpp
//   length = 각 문자열의 길이를 저장한 배열의 주소.
//            nullptr이면 각 문자열의 null 종료 문자('\0')를 기준으로
//            길이를 판단한다.
```

```cpp
//   주의:
```

#### `glShaderSource()`는 GLSL 코드를 컴파일하지 않는다.

```cpp
//     glShaderSource()는 GLSL 코드를 컴파일하지 않는다.
//     실제 컴파일은 glCompileShader()에서 수행한다.
```

```cpp
//     std::string을 사용할 경우 c_str()을 통해
//     const char* 형태의 문자열 포인터를 얻을 수 있다.
```

```cpp
// 예시:
//   std::string sourceText = readShaderFile("scene.vert");
//   const char* source = sourceText.c_str();
```

#### `glShaderSource(vertexShader, 1, &source, nullptr);`

```cpp
//   glShaderSource(vertexShader, 1, &source, nullptr);
```

#### `glCompileShader(GLuint shader)`

```cpp
// glCompileShader(GLuint shader)
```

```cpp
//   역할: Shader 객체에 저장된 GLSL 소스 코드를 컴파일.
```

```cpp
//   shader = 컴파일할 Shader 객체 ID.
```

```cpp
//   주의:
//     함수를 호출했다고 반드시 컴파일에 성공하는 것은 아니다.
```

#### `glGetShaderiv()로 GL_COMPILE_STATUS`를 확인해야 한다.

```cpp
//     glGetShaderiv()로 GL_COMPILE_STATUS를 확인해야 한다.
```

```cpp
// 예시:
```

#### `glCompileShader(vertexShader);`

```cpp
//   glCompileShader(vertexShader);
```

#### `glGetShaderiv(GLuint shader, GLenum pname, GLint* params)`

```cpp
// glGetShaderiv(GLuint shader, GLenum pname, GLint* params)
```

```cpp
//   역할: Shader 객체의 특정 상태 정보를 조회.
```

```cpp
//   shader = 상태를 조회할 Shader 객체 ID.
```

```cpp
//   pname  = 조회할 상태의 종류.
//            GL_COMPILE_STATUS : 컴파일 성공 여부
//            GL_INFO_LOG_LENGTH: 진단 로그의 길이
//            GL_SHADER_TYPE    : Shader 종류
```

```cpp
//   params = 조회한 결과를 저장할 변수의 메모리 주소.
```

```cpp
//   주의:
//     GL_COMPILE_STATUS는 GL_TRUE 또는 GL_FALSE를 반환한다.
```

```cpp
// 예시:
//   GLint success = GL_FALSE;
```

#### `glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);`

```cpp
//   glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
```

```cpp
//   if (success != GL_TRUE) {
//       // 컴파일 실패 처리
//   }
```

#### `glGetShaderInfoLog()`

```cpp
// glGetShaderInfoLog(
//     GLuint shader,
//     GLsizei maxLength,
//     GLsizei* length,
//     GLchar* infoLog
// )
```

```cpp
//   역할: Shader 컴파일 과정에서 생성된 진단 로그를 조회.
```

```cpp
//   shader    = 조회할 Shader 객체 ID.
```

```cpp
//   maxLength = infoLog 버퍼에 저장할 수 있는 최대 문자 수(Byte).
```

```cpp
//   length    = 실제 기록된 문자 수를 저장할 변수의 주소.
//               필요하지 않으면 nullptr 사용 가능.
```

```cpp
//   infoLog   = 진단 로그 문자열을 저장할 메모리 버퍼.
```

```cpp
//   주의:
//     컴파일 실패 시 오류 원인을 확인하는 데 사용한다.
//     컴파일 성공 여부는 GL_COMPILE_STATUS로 판단한다.
```

```cpp
// 예시:
//   char infoLog[1024] = {};
```

#### `glGetShaderInfoLog(vertexShader, 1024, nullptr, infoLog);`

```cpp
//   glGetShaderInfoLog(vertexShader, 1024, nullptr, infoLog);
```

#### `glCreateProgram()`

```cpp
// glCreateProgram()
```

```cpp
//   역할: 새로운 Shader Program 객체를 생성하고 ID를 반환.
```

```cpp
//   매개변수: 없음.
```

```cpp
//   반환값:
//     GLuint 형태의 Shader Program ID.
//     생성에 실패하면 0을 반환한다.
```

```cpp
//   주의:
//     빈 Shader Program 객체를 생성하는 함수이다.
//     Shader를 자동으로 첨부하거나 링크하지 않는다.
```

```cpp
// 예시:
//   GLuint program = glCreateProgram();
```

#### `glAttachShader(GLuint program, GLuint shader)`

```cpp
// glAttachShader(GLuint program, GLuint shader)
```

```cpp
//   역할: Shader 객체를 Shader Program 객체에 첨부.
```

```cpp
//   program = Shader를 첨부할 Shader Program 객체 ID.
```

```cpp
//   shader  = 첨부할 Shader 객체 ID.
```

```cpp
//   주의:
//     Attach는 Shader 객체를 Program에 등록하는 작업이다.
//     실제 링크는 glLinkProgram()을 호출해야 수행된다.
```

```cpp
//     하나의 Shader 객체를 여러 Program에 첨부할 수 있다.
//     일반적인 프로그램에서는 동일 Shader 단계의 객체를
//     하나의 Program에 중복 첨부할 수 없다.
```

```cpp
// 예시:
```

#### `glAttachShader(program, vertexShader);`

```cpp
//   glAttachShader(program, vertexShader);
```

#### `glAttachShader(program, fragmentShader);`

```cpp
//   glAttachShader(program, fragmentShader);
```

#### `glLinkProgram(GLuint program)`

```cpp
// glLinkProgram(GLuint program)
```

```cpp
//   역할: Program에 첨부된 Shader 객체들을 링크하여
//         실행 가능한 Shader Program을 구성.
```

```cpp
//   program = 링크할 Shader Program 객체 ID.
```

```cpp
//   주요 작업:
//     - Shader 단계 간 입력/출력 인터페이스 검사
//     - Attribute 및 Uniform 등의 리소스 정보 결정
//     - Shader 단계들을 연결하여 실행 준비
```

```cpp
//   주의:
//     Link에 실패하면 해당 프로그램을 정상적으로 사용할 수 없다.
//     GL_LINK_STATUS로 성공 여부를 확인해야 한다.
```

```cpp
//     성공적으로 다시 링크하면 일반 Uniform 값이 초기화되고,
//     Uniform Location도 변경될 수 있다.
```

```cpp
// 예시:
```

#### `glLinkProgram(program);`

```cpp
//   glLinkProgram(program);
```

#### `glGetProgramiv(GLuint program, GLenum pname, GLint* params)`

```cpp
// glGetProgramiv(GLuint program, GLenum pname, GLint* params)
```

```cpp
//   역할: Shader Program 객체의 상태 정보를 조회.
```

```cpp
//   program = 상태를 조회할 Shader Program ID.
```

```cpp
//   pname   = 조회할 상태의 종류.
//             GL_LINK_STATUS      : 링크 성공 여부
//             GL_INFO_LOG_LENGTH  : 진단 로그 길이
//             GL_ATTACHED_SHADERS : 첨부된 Shader 개수
```

```cpp
//   params  = 조회한 결과를 저장할 변수의 주소.
```

```cpp
// 예시:
//   GLint success = GL_FALSE;
```

#### `glGetProgramiv(program, GL_LINK_STATUS, &success);`

```cpp
//   glGetProgramiv(program, GL_LINK_STATUS, &success);
```

#### `glGetProgramInfoLog(`

```cpp
// glGetProgramInfoLog(
//     GLuint program,
//     GLsizei maxLength,
//     GLsizei* length,
//     GLchar* infoLog
// )
```

```cpp
//   역할: Shader Program의 링크 관련 진단 로그를 조회.
```

```cpp
//   program   = 조회할 Shader Program ID.
```

```cpp
//   maxLength = 로그를 저장할 버퍼의 최대 크기(Byte).
```

```cpp
//   length    = 실제 기록된 문자 수를 저장할 변수의 주소.
//               불필요하면 nullptr 가능.
```

```cpp
//   infoLog   = 로그를 저장할 메모리 버퍼.
```

```cpp
// 예시:
//   char infoLog[1024] = {};
```

#### `glGetProgramInfoLog(program, 1024, nullptr, infoLog);`

```cpp
//   glGetProgramInfoLog(program, 1024, nullptr, infoLog);
```

#### `glUseProgram(GLuint program)`

```cpp
// glUseProgram(GLuint program)
```

```cpp
//   역할: 현재 OpenGL Context에서 사용할 Shader Program을 선택.
```

```cpp
//   program = 활성화할 Shader Program ID.
//             0을 전달하면 현재 Program 사용을 해제한다.
```

```cpp
//   주의:
//     성공적으로 링크된 Program을 사용해야 한다.
```

#### `glUseProgram()`은 Program 객체를 삭제하지 않는다.

```cpp
//     glUseProgram()은 Program 객체를 삭제하지 않는다.
```

```cpp
//     다른 Program을 활성화하더라도 이전 Program의 Uniform 값은 유지된다.
//     실제 Shader 실행은 이후 Draw Call 등에서 이루어진다.
```

```cpp
// 예시:
```

#### `glUseProgram(program);`

```cpp
//   glUseProgram(program);
```

#### `glDetachShader(GLuint program, GLuint shader)`

```cpp
// glDetachShader(GLuint program, GLuint shader)
```

```cpp
//   역할: Program에 첨부된 Shader 객체를 분리.
```

```cpp
//   program = 대상 Shader Program ID.
//   shader  = 분리할 Shader 객체 ID.
```

```cpp
//   주의:
//     링크에 성공한 Program에서는 Shader를 분리해도
//     이미 링크된 실행 코드를 계속 사용할 수 있다.
```

```cpp
// 예시:
```

#### `glDetachShader(program, vertexShader);`

```cpp
//   glDetachShader(program, vertexShader);
```

#### `glDeleteShader(GLuint shader)`

```cpp
// glDeleteShader(GLuint shader)
```

```cpp
//   역할: Shader 객체를 삭제 대상으로 지정.
```

```cpp
//   shader = 삭제할 Shader 객체 ID.
```

```cpp
//   주의:
//     Shader가 Program에 첨부되어 있다면 실제 삭제는
//     해당 Shader가 모든 Program에서 분리된 이후 이루어진다.
```

```cpp
// 예시:
```

#### `glDeleteShader(vertexShader);`

```cpp
//   glDeleteShader(vertexShader);
```

#### `glDeleteProgram(GLuint program)`

```cpp
// glDeleteProgram(GLuint program)
```

```cpp
//   역할: Shader Program 객체를 삭제 대상으로 지정.
```

```cpp
//   program = 삭제할 Shader Program ID.
```

```cpp
//   주의:
//     현재 사용 중인 Program은 사용이 해제될 때 실제 삭제된다.
//     Program 삭제는 Buffer나 VAO 삭제와 별개의 작업이다.
```

```cpp
// 예시:
```

#### `glDeleteProgram(program);`

```cpp
//   glDeleteProgram(program);
```

### 2. Uniform

```cpp
// [기본 개념]
```

```cpp
// Uniform:
//   GLSL에서 선언하는 프로그램 공통 입력 변수.
```

```cpp
//   CPU 측 OpenGL 코드에서 값을 설정하고,
//   Shader가 실행될 때 해당 값을 읽어서 계산에 사용한다.
```

```cpp
// 예시 (GLSL):
//   uniform mat4 uMVP;
//   uniform vec4 uColor;
//   uniform float uTime;
```

```cpp
// 특징:
//   - Vertex Attribute와 달리 정점마다 자동으로 값이 바뀌지 않는다.
//   - 동일 Draw Call 동안 모든 Shader 실행에서 같은 값을 사용한다.
//   - Uniform 값은 Shader Program 객체에 저장된다.
//   - Program을 비활성화해도 Uniform 값이 유지된다.
//   - 성공적으로 다시 링크하면 일반 Uniform 값이 초기화된다.
```

```cpp
// Uniform 설정 과정:
//   1. Shader Program 링크
//   2. glGetUniformLocation()으로 Uniform 위치 조회
//   3. glUseProgram()으로 Program 활성화
//   4. glUniform*()으로 Uniform 값 설정
```

```cpp
// DSA 스타일에서는 glProgramUniform*()을 이용하여
// Program을 활성화하지 않고도 특정 Program의 값을 설정할 수 있다.
```

#### `glGetUniformLocation(GLuint program, const GLchar* name)`

```cpp
// glGetUniformLocation(GLuint program, const GLchar* name)
```

```cpp
//   역할: 지정한 Shader Program 내부에서 Uniform Location 조회.
```

```cpp
//   program = Uniform을 조회할 Shader Program 객체 ID.
```

```cpp
//   name    = Uniform 변수의 이름.
//             GLSL에 선언한 변수 이름과 일치해야 한다.
```

```cpp
//   반환값:
//     GLint 형태의 Uniform Location.
```

```cpp
//     -1 : 해당 이름의 활성 Uniform이 존재하지 않거나
//          최적화 등에 의해 제거되어 위치를 조회할 수 없는 경우.
```

```cpp
//   주의:
//     Uniform Location은 Program마다 독립적으로 관리된다.
//     서로 다른 Program에서 같은 이름을 사용해도 Location은 다를 수 있다.
```

```cpp
//     Program을 다시 링크하면 Location을 다시 조회해야 한다.
```

```cpp
//     Location은 CPU 메모리 주소나 GPU 메모리 주소가 아니라
//     Program 내부의 Uniform을 식별하는 번호이다.
```

```cpp
// 예시:
//   GLint location = glGetUniformLocation(program, "uMVP");
```

#### `glUniform1f(GLint location, GLfloat v0)`

```cpp
// glUniform1f(GLint location, GLfloat v0)
```

```cpp
//   역할: 현재 활성화된 Program의 float Uniform에 값 하나 설정.
```

```cpp
//   location = Uniform Location.
//   v0       = 전달할 float 값.
```

```cpp
// 예시 (GLSL):
//   uniform float uTime;
```

```cpp
// 예시 (C++):
```

#### `glUniform1f(location, 1.5f);`

```cpp
//   glUniform1f(location, 1.5f);
```

#### `glUniform2f(GLint location, GLfloat v0, GLfloat v1)`

```cpp
// glUniform2f(GLint location, GLfloat v0, GLfloat v1)
```

```cpp
//   역할: 현재 활성화된 Program의 vec2 Uniform 값 설정.
```

```cpp
//   location = Uniform Location.
//   v0       = 첫 번째 float 성분.
//   v1       = 두 번째 float 성분.
```

```cpp
// 예시 (GLSL):
//   uniform vec2 uPosition;
```

```cpp
// 예시 (C++):
```

#### `glUniform2f(location, 0.5f, 0.25f);`

```cpp
//   glUniform2f(location, 0.5f, 0.25f);
```

#### `glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)`

```cpp
// glUniform3f(GLint location, GLfloat v0, GLfloat v1, GLfloat v2)
```

```cpp
//   역할: 현재 활성화된 Program의 vec3 Uniform 값 설정.
```

```cpp
//   location = Uniform Location.
//   v0       = 첫 번째 float 성분.
//   v1       = 두 번째 float 성분.
//   v2       = 세 번째 float 성분.
```

```cpp
// 예시 (GLSL):
//   uniform vec3 uColor;
```

```cpp
// 예시 (C++):
```

#### `glUniform3f(location, 1.0f, 0.0f, 0.0f);`

```cpp
//   glUniform3f(location, 1.0f, 0.0f, 0.0f);
```

#### `glUniform4f(`

```cpp
// glUniform4f(
//     GLint location,
//     GLfloat v0,
//     GLfloat v1,
//     GLfloat v2,
//     GLfloat v3
// )
```

```cpp
//   역할: 현재 활성화된 Program의 vec4 Uniform 값 설정.
```

```cpp
//   location = Uniform Location.
//   v0       = 첫 번째 float 성분.
//   v1       = 두 번째 float 성분.
//   v2       = 세 번째 float 성분.
//   v3       = 네 번째 float 성분.
```

```cpp
//   주의:
```

#### `glUniform4f()는 float 성분 네 개를 전달하는 함수다.`

```cpp
//     glUniform4f()는 float 성분 네 개를 전달하는 함수다.
//     mat4 Uniform을 설정하는 함수가 아니다.
```

```cpp
// 예시 (GLSL):
//   uniform vec4 uColor;
```

```cpp
// 예시 (C++):
```

#### `glUniform4f(location, 1.0f, 0.0f, 0.0f, 1.0f);`

```cpp
//   glUniform4f(location, 1.0f, 0.0f, 0.0f, 1.0f);
```

#### `glUniform1i(GLint location, GLint v0)`

```cpp
// glUniform1i(GLint location, GLint v0)
```

```cpp
//   역할: 현재 활성화된 Program의 int Uniform 값 설정.
```

```cpp
//   location = Uniform Location.
//   v0       = 전달할 정수 값.
```

```cpp
//   주의:
//     bool, sampler 계열 Uniform을 설정할 때도 사용한다.
```

```cpp
// 예시 (GLSL):
//   uniform int uMode;
```

```cpp
// 예시 (C++):
```

#### `glUniform1i(location, 2);`

```cpp
//   glUniform1i(location, 2);
```

#### `glUniformMatrix4fv(`

```cpp
// glUniformMatrix4fv(
//     GLint location,
//     GLsizei count,
//     GLboolean transpose,
//     const GLfloat* value
// )
```

```cpp
//   역할: 현재 활성화된 Shader Program의 mat4 Uniform에
//         4x4 float 행렬 데이터를 전달.
```

```cpp
//   location  = Uniform Location.
```

```cpp
//   count     = 전달할 4x4 행렬의 개수.
//               mat4 하나를 전달할 경우 1.
```

```cpp
//   transpose = 행렬 전치 여부.
//               GL_FALSE : 전치하지 않음.
//               GL_TRUE  : 전치하여 전달.
```

```cpp
//   value     = 행렬 데이터가 저장된 메모리의 시작 주소.
//               float 배열 또는 glm::value_ptr() 등을 사용한다.
```

```cpp
//   주의:
//     GLSL의 mat4 Uniform에 사용할 수 있다.
//     GL_FALSE는 정규화 여부가 아니라 전치 여부를 의미한다.
```

```cpp
//     GLM의 일반적인 행렬 메모리 배치에서는 GL_FALSE를 사용한다.
```

```cpp
// 예시 (GLSL):
//   uniform mat4 uMVP;
```

```cpp
// 예시 (C++):
```

#### `glUniformMatrix4fv(`

```cpp
//   glUniformMatrix4fv(
//       location,
//       1,
//       GL_FALSE,
//       glm::value_ptr(MVP)
//   );
```

#### `glProgramUniformMatrix4fv(`

```cpp
// glProgramUniformMatrix4fv(
//     GLuint program,
//     GLint location,
//     GLsizei count,
//     GLboolean transpose,
//     const GLfloat* value
// )
```

```cpp
//   역할: 지정한 Shader Program의 mat4 Uniform 값을 직접 설정.
```

```cpp
//   program   = Uniform을 설정할 Shader Program ID.
```

```cpp
//   location  = 해당 Program에서 조회한 Uniform Location.
```

```cpp
//   count     = 전달할 행렬 개수.
```

```cpp
//   transpose = 행렬 전치 여부.
```

```cpp
//   value     = 행렬 데이터가 저장된 메모리의 시작 주소.
```

```cpp
//   특징:
//     - glUseProgram()을 호출하지 않아도 Uniform을 설정할 수 있다.
//     - 현재 활성화된 Shader Program은 변경되지 않는다.
//     - 지정한 Program의 Uniform 상태만 변경한다.
```

```cpp
//   주의:
//     location은 반드시 해당 Program에서 조회한 값을 사용해야 한다.
//     Program은 성공적으로 링크된 상태여야 한다.
```

```cpp
// 예시:
//   GLint locB = glGetUniformLocation(programB, "uMVP");
```

#### `glProgramUniformMatrix4fv(`

```cpp
//   glProgramUniformMatrix4fv(
//       programB,
//       locB,
//       1,
//       GL_FALSE,
//       glm::value_ptr(MVP)
//   );
```

#### `glProgramUniform4f(`

```cpp
// glProgramUniform4f(
//     GLuint program,
//     GLint location,
//     GLfloat v0,
//     GLfloat v1,
//     GLfloat v2,
//     GLfloat v3
// )
```

```cpp
//   역할: 지정한 Shader Program의 vec4 Uniform 값을 직접 설정.
```

```cpp
//   program  = Uniform 값을 설정할 Program ID.
//   location = 해당 Program의 Uniform Location.
//   v0       = 첫 번째 float 성분.
//   v1       = 두 번째 float 성분.
//   v2       = 세 번째 float 성분.
//   v3       = 네 번째 float 성분.
```

```cpp
// 예시:
```

#### `glProgramUniform4f(`

```cpp
//   glProgramUniform4f(
//       program,
//       location,
//       1.0f, 0.0f, 0.0f, 1.0f
//   );
```

