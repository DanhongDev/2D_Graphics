# Matrix

### Indentity Matrix
```cpp
glm::mat4 customeMatrix = glm::mat4(
	1.f, 0.f, 0.f, 0.f,
	0.f, 1.f, 0.f, 0.f,
	0.f, 0.f, 1.f, 0.f,
	0.f, 0.f, 0.f, 1.f
);
glm::mat4 indentity = glm::mat4(1.0f);
```

### Translation
![[Pasted image 20261130133110.png]]
```cpp
glm::translate(glm::mat4(1.f), glm::vec3(x,y,z));
```

### Scale
![[Pasted image 20261130133203.png]]
```cpp
glm::scale(glm::mat4(1.f), glm::vec3(x,y,z));
```

### Rotate
![[Pasted image 20261130133242.png]]
```cpp
glm::rotate(glm::mat4(1.f), glm::radians(angle), glm::vec3(x,y,z))
//angle은 radian
```

# GLSL
## 1. VertexShader

```cpp
#version 450 core

layout (location=8) in vec2 aVertexPosition; 
layout (location=9) in vec3 aVertexColor;
layout (location=0) out vec3 vColor;

uniform mat4 transform_mat;

void main() 
{
	 gl_Position = transform_mat * vec4(aVertexPosition, 0.0, 1.0);
	 vColor = aVertexColor;
}
```

- 위치 입력 `aVertexPosition(vec2)`와 색상 입력 `aVertexColor(vec3)`을 받는다.
- 정점 색상은 `vColor`로 넘긴다
- `uniform mat4 transform_mat`을 통해 변환 행렬을 읽는다.
- `gl_Position = transform_mat * vec4(aVertexPosition, 0.f, 1.f)`으로 위치를 변환한다.
### Step bt step

1. 항등, 이동, 회전, 스케일 행렬을 만들고 하나의 변환 행렬로 결합한다.
2. `glUiformMatrix4fv`를 사용해 C++ 프로그램의 행렬을 Vertex Shader에 전달한다.
3. 단순한 컬러 사각형등의 객체를 렌더링하고 변환을 적용한다.
> [!warning] Shader Program 활성화 상태와 uniform의 위치를 확인한 뒤 행렬을 보내야 한다.

## 2. Uniform

- uniform은 한 번의 드로우 호출 동안 여러 vertex, fragment에 공통으로 사용되는 전역 입력 값
- CPU 앱에서 GPU 셰이더로 데이터를 전달할 때 사용
- 셰이더 내부에서는 읽기 전용으로 취급되며, 드로우 호출 사이에는 값을 바꿀 수 있다.
- 예: 변환 행렬, 조명 매개변수, 텍스처 샘플러

### Uniform vs Attribute
- #### Uniform
	- 동일 드로우에서 모든 vertex, fragment가 공유하는 값 (모델행렬, 조명)
	- `glUniform*`계열로 설정
- #### Attribute
	- 정점마다 달라지는 값이며 Vertex Shader 입력에 사용 (위치, 법선, UV, 색상)
	- `glEnableVertexArrayAttrib`등으로 vertex 데이터 형식을 지정


> [!note] Orthographic Projection API (직교 투영 API)
> 	- 직교 투영은 깊이에 따라 물체의 겉보기 크기를 바꾸지 않는 평행 투영이다.
> 	- 화면의 지정 영역을 직사각형으로 잘라 투영할 수 있다.
> 	- 현대에서는 `glm::ortho`로 행렬을 만들어 셰이더에 전달한다.
> 	`ortho(float left, float right, float bottom, float top, float near, float far);`

# Matrix Conventions
## Column-Major vs Row-Major
- ### Column-Major
	- GLM과 OpenGL의 기본 행렬 레이아웃
		- m[0], m[1], m[2], m[3],
		- m[4], m[5], m[6], m[7],
		- m[8], m[9], m[10], m[11],
		- m[12], m[13], m[14], m[15]
- ### Row-Major
	- m[0], m[4], m[8], m[12],
	- m[1], m[5], m[9], m[13],
	- m[2], m[6], m[10], m[14],
	- m[3], m[7], m[11], m[15]

# MVP Matrix in GLM
```cpp
float cameraPosition, cameraTarget, upVector, radians(45.0);

glm::mat4 model = glm::mat4(1.f);
glm::mat4 view = glm::lookAt(cameraPosition, cameraTarget, upVector);
glm::mat4 projection = glm::perspective(radians(45.0), aspectRatio, nearPlane, farPlane);

glm::mat4 mvp = projection * view * model;

glm::mat4 transformPosition = mvp * vec4(position, 1.0);
```

