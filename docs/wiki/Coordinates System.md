# Coordinates System: Wiki & OpenGL API

> **범위**: 2D Graphics Pipeline에 따른 Model, Camera(View), NDC, Viewport Transformation
> **관련 예제**: 

## 핵심 개념

| 용어/객체                               | 역할                                                                               |
| ----------------------------------- | -------------------------------------------------------------------------------- |
| Local Space (Object Space)          | Object 자체의 원점과 좌표축을 기준으로 정점의 위치를 표현하는 좌표 공간.                                     |
| World Space                         | 모든 Object와 Camera가 공통으로 사용하는 월드 좌표 공간.                                           |
| View Space (Camera Space)           | Camera의 위치를 원점으로 하고 Camera의 방향 벡터를 좌표축으로 사용하는 좌표 공간.                             |
| Clip Space                          | Projection Matrix가 적용된 좌표 공간으로, Perspective Division 이전에 Clipping이 수행되는 공간.      |
| NDC (Normalized Device Coordinates) | Clip Space 좌표를 동차 좌표의 \(w\) 성분으로 나누어 정규화한 좌표 공간. 기본 OpenGL의 가시 범위는 각 축의 [-1, 1]. |
| Window Space                        | NDC에 Viewport Transform 및 깊이 범위 변환을 적용한 좌표 공간.                                   |
| Coordinate Transform                | 하나의 좌표 공간에서 표현된 좌표를 다른 좌표 공간의 좌표로 변환하는 과정.                                       |
| Origin                              | 각 좌표계의 기준이 되는 원점.                                                                |
| Basis Vector (기저 벡터)                | 좌표계의 각 축을 구성하며 해당 좌표계에서 방향과 위치를 표현하는 기준 벡터.                                      |
| Orthonormal Basis (정규 직교 기저)        | 서로 직교하고 각각의 길이가 1인 기저 벡터의 집합. Camera의 좌표축을 구성하는 데 사용.                            |
| Homogeneous Coordinates (동차 좌표)     | 좌표에 추가 성분을 도입하여 Translation을 포함한 여러 좌표 변환을 행렬 곱셈으로 표현할 수 있도록 하는 좌표 표현 방식.        |

## 2D Graphics Pipeline: Coordinate Systems

![Pipeline](./Images/Pipeline.png)

- Model Coordinates: 각 모델이 독자적으로 사용하는 좌표계
- World Coordinates: 모델을 여러 객체로 배치하는 공통 좌표계
- Camera(view) Coordinates: 카메라 시점에서 장면을 표현하는 좌표계
- NDC: 중심이 원점이고 한 변 길이가 2인 표정 정사각형($[-1, 1] \times [-1,1]$) 좌표계

> [!NOTE]
> Model -> World -> View -> NDC -> Windows 순서의 좌표 변환을 기억

## Model System
### (1/4)

![1](./Images/Model_System_1.png)![Pipeline](./Images/1.png)

- 삼각형 메쉬 등의 기하 데이터는 모델 자체의 좌표계에서 정의된다.
- 가장 단순한 경우 모델 좌표계와 월드 좌표계가 일치할 수 있다.
- 그림은 모델 공간의 작은 객체가 원점 부근에 놓은 모습
> [!NOTE]
> 모델 메쉬를 재사용하려면 정점을 바꾸기 보다 **모델 변환 행렬**을 바꾸는 편이 일반적

### (2/4)

![2](./Images/2.png)![Pipeline](./Images/2.png)

- 월드 장면을 만들 때 모델을 하나 이상 instantiate object를 배치한다.
- 모델 instance의 크기, 방향, 위치를 정하기 위해 **변환 행렬**이 필요하다.
- 이를 **모델 변환**, **모델->객체 변환** 또는 **모델->월드 변환**이라고 부른다.
> [!NOTE]
> 하나의 메쉬를 여러 위치에 배치하더라도 같은 정점 버퍼를 공유할 수 있다.

### (3/4)

![3](./Images/3.png)![Pipeline](./Images/3.png)

- Model은 자신의 좌표계에서 기하학적 속성을 정의한다.
- 객체는 모델을 월드 좌표계에 배치한 한 개의 instance이다.
- 하나의 모델로부터 여러 객체를 만들 수 있다.
- 그림의 M<sub>1</sub>, M<sub>2</sub>, M<sub>3</sub>는 각 객체에 서로 다른 변환을 적용

### (4/4)

![4](./Images/4.png)![Pipeline](./Images/4.png)

- 모델 변환은 메쉬 정점의 위치 좌표에 적용한다.
- 실시간 조명을 계산할 때 법선도 변환해야 한다.
- 텍스처 좌표와 토폴로지(정점 연결 정보)는 일반적으로 이 위치 변환의 영향을 받지 않는다.

### SRT Technique

- 모델 변환을 만드는 대표적 방법이다. (Scale -> Rotate -> Translate)
- 필요하다면 먼저 모델을 자신의 원점으로 이동시킨다.
- 목표 크기로 Scale하고 목표 방향으로 Rotate한다음 목표 위치로 Translate한다.
- 열벡터 관례에서 $M = TRS$로 합성한다.

## Camera(View) System

### 2D Camera Specs(명세)

![Camera_Specs](./Images/Camera_Specs.png)


- 2D 카메라는 월드 좌표계 안의 방향을 가진 직사각형 영역으로 모델링한다.
- 이를 월드를 들여다보는 창(window)으로 생각할 수 있다.
- Camera Specs: 중심 $C^w = (C_x, C_y)$, 오른쪽 단위 방향 $\vec{u}$, 위쪽 단위 방향 $\vec{v}$, 너비 W, 높이 H

> [!NOTE]
> 그림 하단의 $O, \vec{i}, \vec{j}$는 월드 좌표계이다.

- $\vec{u}$와 $\vec{v}$는 각각 단위 길이여야 한다. $|\vec{u}|=|\vec{v}|=1$
- 둘은 직교해야 한다. $\vec{u} \cdot \vec{v}=0$
- 두 기저벡터의 행렬식이 양수가 되어야 한다.

### Camera Motion

- 카메라의 중심과 방향, 크기 정보는 **월드 좌표계**에서 정의된다.
- Translate: $C^w \leftarrow C^w + \vec{t}$
- Rotate: $\vec{u} \leftarrow R_{\theta^\circ}\vec{i},\vec{v} \leftarrow R_{\theta^\circ}\vec{j}$
- Zoom: $W \leftarrow \beta W,H \leftarrow \beta H$

### Camera(View) Coordinate System

![Camera_Coordinate_System](./Images/Camera_Coordinate_System.png)

- 뷰포트에 보이는 이미지는 카메라 창 내부에 있는 월드 장면의 일부이다.
- 월드에서 기울어져 있는 카메라 창을 카메라 기준의 축 정렬 직사각형으로 바꾸면 계산이 쉬워진다.
- 카메라 창 밖의 물체는 컬링, 클리핑, 시저 등의 과정으로 제거되거나 표시되지 않는다.

> [!NOTE]
> 물체를 실제로 움직이지 않고 좌표계를 바꾸어 카메라를 원점에 둔 것처럼 계산한다.

- 카메라 좌표계에서는 카메라 창의 중심이 원점이 된다 $C^v = (0,0)$
- 월드에서의 오른쪽 방향 $\vec{u}$는 뷰 좌표계의 $(1,0)$에 대응한다.
- 월드에서의 위쪽 방향 $\vec{v}$는 뷰 좌표계의 $(0,1)$에 대응한다.

> [!NOTE]
> 모든 물체의 좌표를 카메라의 두 축에 투영하고 카메라 중심만큼 빼는 과정이다.

### World-to-Camera Transformation

#### (1/4)

![World-to-Camera_Transform_1](./Images/World-to-Camera_Transform_1.png)

- World system의 객체를 Camera sytem으로 변환한다.
- 이 변환을 통해 카메라 시점에서 보이는 장면을 정의한다.
- 그림은 회전된 월드의 카메라 창을 표준 축 정렬 영역으로 대응시킨다.
> [!NOTE]
> 실제로 카메라가 움직이면 배경 객체들이 반대 방향으로 움직이는 것처럼 보인다.

#### (2/4)

![World-to-Camera_Transform_2](./Images/World-to-Camera_Transform_2.png)

- 월드의 카메라 중심 $C^W$를 카메라 좌표계 원점 $(0,0)$으로 옮긴다.
- 카메라 방향 $\vec{u},\vec{v}$를 각각 표준 $x$축 $(1,0)$과 $y$축 $(0,1)$로 옮긴다.
- 결과적으로 카메라 창이 축 정렬된 상태가 된다.
#### (3/4)

![World-to-Camera_Transform_3](./Images/World-to-Camera_Transform_3.png)

- 뷰 변환 행렬을 바로 구하기보다 카메라 -> **월드 변환부터 구하는 것이 쉽다.**
- 카메라 -> 월드 행렬은 표준 카메라 창을 월드의 회전된 카메라 창으로 보낸다.
- 두 행렬은 서로 역행렬 관계다. $M_{cam} = M^{-1}_{view}$

#### +Camera-to-World Transformation

![Camera-to-World_Transform](./Images/Camera-to-World_Transform.png)

- 카메라 좌표계를 월드 좌표계로 보내는 행렬이다.
- 카메라 오른쪽 벡터 $\vec{u}=(u_x,u_y)$, 위쪽 벡터 $\vec{v}=(v_x,v_y)$, 중심 $C=(Cx,Cy)$을 사용한다.
- $$ M_{\text{cam}} = \begin{bmatrix} u_x & v_x & C_x \\ u_y & v_y & C_y \\ 0 & 0 & 1 \end{bmatrix} $$
- $M_{cam}=M_{view}^{-1}$이다.

#### (4/4)

![World-to-Camera_Transform_4](./Images/World-to-Camera_Transform_4.png)

- $M_{view}$는 $M_{cam}$(Camera-to-World 행렬)의 역행렬이다.
- 직교 단위 방향 $\vec{u}$와 $\vec{v}$를 사용하면 $$M_{view} = M_{cam}^{-1} = \begin{bmatrix} u_{\hat{\imath}} & u_{\hat{\jmath}} & -\hat{u} \cdot C \\ v_{\hat{\imath}} & v_{\hat{\jmath}} & -\hat{v} \cdot C \\ 0 & 0 & 1 \end{bmatrix} $$
- 각 행은 월드 위치에서 카메라 위치를 뺀 벡터를 카메라의 오른쪽, 위쪽 축으로 투영한다.

#### Example

$C^w = (2,-3)$, $\hat{u}=(0,-1)$, $\hat{v}=(1,0)$ 에서
월드 좌표계위의 점 $P_0^w=(3,-2)$, $P_1^w=(2,-4)$, $P_2^w=(3,-3)$을 카메라 좌표로 옮긴다.

![Model-to-Camera_Example1](./Images/Model-to-Camera_Example1.png)

![Model-to-Camera_Example2](./Images/Model-to-Camera_Example2.png)

### Inverse of Affine Transformation

#### $$ \begin{bmatrix} a & b \\ c & d \end{bmatrix}^{-1} = \frac{1}{ad - bc} \begin{bmatrix} d & -b \\ -c & a \end{bmatrix}, \quad ad - bc \neq 0 $$

#### $$ (\mathrm{A} \circ \mathrm{B})^{-1} = \mathrm{B}^{-1} \circ \mathrm{A}^{-1} $$

#### $$\begin{aligned} \mathrm{A} &= \mathrm{T}_{\vec{v}} \circ \mathrm{L} \\[8pt] \mathrm{A}^{-1} &= (\mathrm{T}_{\vec{v}} \circ \mathrm{L})^{-1} \\[8pt] \implies \mathrm{A}^{-1} &= \mathrm{L}^{-1} \circ \mathrm{T}_{\vec{v}}^{-1} \\[8pt] \implies \mathrm{A}^{-1} &= \mathrm{L}^{-1} \circ \mathrm{T}_{-\vec{v}} \end{aligned} $$

## NDC System

### Camera-to-NDC Transform

#### (1/3)

- Model -> World -> Camera(View) -> NDC
- 카메라 좌표계의 영역을 표준 정규화 장치 좌표 정사각형으로 대응시킨다.
- 마지막에 $M_{viewport}$로 NDC를 화면/픽셀 좌표에 매핑한다.

#### (2/3)

![Camera-to-NDC_1](./Images/Camera-to-NDC_1.png)

- 카메라 좌표계에서 보이는 창은 원점 중심의 너비 W, 높이 H인 축 정렬 직사각형이다.
- 이를 원점 중심의 너비 2, 높이 2인 표준 NDC 정사각형으로 보낸다.
- 필요한 비율은 $x = 2/W$, $y = 2/H$이다.

#### (3/3)

##### $$ \mathrm{M}_{NDC} = \mathrm{H}_{\left\langle \frac{2}{W}, \frac{2}{H} \right\rangle} = \begin{bmatrix} 2/W & 0 & 0 \\ 0 & 2/H & 0 \\ 0 & 0 & 1 \end{bmatrix} $$

![Camera-to-NDC_2](./Images/Camera-to-NDC_2.png)

- 원점 중심의 카메라 창(WxH)을 표준 NDC 영역(2x2)으로 변환한다.

### World-to-NDC Transform

#### (1/2)

- $M_{view}$(World -> View)와 $M_{NDC}$(View -> NDC)를 합성한다.
- $M_{W \rightarrow NDC} = M_{NDC} \cdot M_{View}$이다.
- 이 행렬은 월드의 회전된 카메라 창을 NDC의 표준 정사각형으로 대응시킨다.

#### (2/2)

![World-to-NDC](./Images/World-to-NDC.png)

- World 공간에서 회전된 카메라 창을 View 변환으로 축 정렬한 다음 NDC로 정규화하는 과정을 보여준다.
- $M_{view}$는 원점과 기저 방향을 맞추고, $M_{NDC}$는 너비와 높이를 2로 맞춘다.

### Viewing an Object: Model-to-NDC Transform

#### (1/3)

- Model Coordinate를 곧바로 NDC로 보내려면  Model -> World, World-> View, View -> NDC 변환을 모두 결합
- $M_{M \rightarrow NDC} = M_{V \rightarrow NDC} \cdot M_{W \rightarrow V} \cdot M_{M \rightarrow W}$

#### (2/3)

![Model-to-NDC](./Images/Model-to-NDC.png)

- Model 공간의 물체를 World 공간에 배치하고 Camera 시점으로 변환한 뒤 표준 NDC 영역에 옮기는 과정
- 각 변환의 기능: $M_M$은 객체 배치, $M_{view}$는 카메라 기준화, $M_{NDC}$는 화면 영역의 정규화

#### (3/3)

- $M_{M \rightarrow NDC} = M_{NDC} \cdot M_{view} \cdot M_{model}$
- 이 행렬을 **Vertex Shader**에 전달한다.
- **Vertex Shader**는 모델 좌표의 정점을 변환해 클립 공간/NDC에 대응되는 좌표를 만든다.
- 이후 단게가 Rasterizer하고 색상을 계산해 객체를 그린다.

### WYSIWYG(What you see is Whay you get)

#### (1/2)

![WYSIWYG](./Images/WYSIWYG.png)

- 카메라에서 본 비율과 실제 표시되는 화면 비율이 일치하는 상태를 의미
- 왜곡 없는 표시를 위해 카메라 창과 뷰포트의 가로세로 비율을 같게 해야 한다.
- 카메라 창의 종횡비는 $\alpha = W/H$이다.

#### (2/2)

- 먼저 퓨보트의 너비 $W_{vp}$와 높이 $H_{vp}$를 설정한 후, 같은 가로세로 비율을 갖도록 카메라창의 W와 H를 지정
- 핵심은 $W/H = W_{vp}/H_{vp}$이다.
- 하나의 축 크기를 고정하면 다른 축은 이 비율을 유지하도록 계산한다.

## 전체 과정

![Total_TransformFlow](./Images/Total_TransformFlow.png)

- Model 좌표에서 시작해 $M_{model} \rightarrow M_{view} \rightarrow M_{NDC} \rightarrow M_{viewport}$를 거쳐 화면 픽셀 위치로 도달하는 전체 흐름
- 최종적으로 창의 지정된 뷰포트 영역과 프레임버퍼에 결과가 기록된다.

---

# API

## 1. OpenGL API

### `glGetUniformLocation(GLuint program, const GLchar* name)`
```
// glGetUniformLocation(GLuint program, const GLchar* name)
//   역할: 지정한 Shader Program의 활성 Uniform Location을 조회.
//   program = 성공적으로 Link된 Shader Program ID.
//   name = 조회할 Uniform의 이름.
//   반환값: GLint 형태의 Location. 찾을 수 없으면 -1.
//   주의: Location은 Program마다 다르며 성공적인 재Link 후 다시 조회한다.
//     -1을 표현할 수 있도록 GLuint가 아닌 GLint를 사용한다.
//     매 프레임 조회하기보다 Link 이후 저장하여 재사용할 수 있다.
//   예: GLint location = glGetUniformLocation(program, "uView");

```

### `glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)`
```
// glProgramUniformMatrix3fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)
//   역할: 지정한 Shader Program의 mat3 Uniform에 행렬 데이터를 전달.
//   program = 대상 Shader Program ID.
//   location = 대상 Uniform Location.
//   count = 전달할 행렬의 개수.
//   transpose = GL_FALSE: Column-major 데이터 / GL_TRUE: Row-major 데이터.
//   value = 행렬 데이터의 시작 주소.
//   반환값: 없음(void).
//   주의: glUseProgram() 호출 없이 지정한 Program에 전달할 수 있다.
//     GLSL Uniform 자료형은 mat3여야 한다. 행렬 하나는 9개 float 성분이다.
//     location이 -1이면 전달을 무시한다.
//     A3의 Column-major 행렬은 GL_FALSE로 전달한다.
//     A3의 mat3 구현에 직접 사용하거나 대체할 수 있다.
//   예: glProgramUniformMatrix3fv(program, location, 1, GL_FALSE, view.m.data());

```

### `glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)`
```
// glUniformMatrix3fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)
//   역할: 현재 활성화된 Shader Program의 mat3 Uniform에 행렬 데이터를 전달.
//   location = 대상 Uniform Location.
//   count = 전달할 행렬의 개수.
//   transpose = GL_FALSE: Column-major 데이터 / GL_TRUE: Row-major 데이터.
//   value = 행렬 데이터의 시작 주소.
//   반환값: 없음(void).
//   주의: 먼저 glUseProgram()으로 대상 Program을 활성화해야 한다.
//     GLSL Uniform 자료형은 mat3여야 한다. 행렬 하나는 9개 float 성분이다.
//     location이 -1이면 전달을 무시한다.
//     A3의 Column-major 행렬은 GL_FALSE로 전달한다.
//     A3의 mat3 구현에 직접 사용하거나 대체할 수 있다.
//   예: glUniformMatrix3fv(location, 1, GL_FALSE, view.m.data());

```

### `glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)`
```
// glProgramUniformMatrix4fv(GLuint program, GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)
//   역할: 지정한 Shader Program의 mat4 Uniform에 행렬 데이터를 전달.
//   program = 대상 Shader Program ID.
//   location = 대상 Uniform Location.
//   count = 전달할 행렬의 개수.
//   transpose = GL_FALSE: Column-major 데이터 / GL_TRUE: Row-major 데이터.
//   value = 행렬 데이터의 시작 주소.
//   반환값: 없음(void).
//   주의: glUseProgram() 호출 없이 지정한 Program에 전달할 수 있다.
//     GLSL Uniform 자료형은 mat4여야 한다. 행렬 하나는 16개 float 성분이다.
//     location이 -1이면 전달을 무시한다.
//     A3의 Column-major 행렬은 GL_FALSE로 전달한다.
//     mat4 기반 구현으로 변경하는 경우 사용하는 확장 API이다.
//   예: glProgramUniformMatrix4fv(program, location, 1, GL_FALSE, glm::value_ptr(view4));

```

### `glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)`
```
// glUniformMatrix4fv(GLint location, GLsizei count, GLboolean transpose, const GLfloat* value)
//   역할: 현재 활성화된 Shader Program의 mat4 Uniform에 행렬 데이터를 전달.
//   location = 대상 Uniform Location.
//   count = 전달할 행렬의 개수.
//   transpose = GL_FALSE: Column-major 데이터 / GL_TRUE: Row-major 데이터.
//   value = 행렬 데이터의 시작 주소.
//   반환값: 없음(void).
//   주의: 먼저 glUseProgram()으로 대상 Program을 활성화해야 한다.
//     GLSL Uniform 자료형은 mat4여야 한다. 행렬 하나는 16개 float 성분이다.
//     location이 -1이면 전달을 무시한다.
//     A3의 Column-major 행렬은 GL_FALSE로 전달한다.
//     mat4 기반 구현으로 변경하는 경우 사용하는 확장 API이다.
//   예: glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(view4));

```

### `glViewport(GLint x, GLint y, GLsizei width, GLsizei height)`
```
// glViewport(GLint x, GLint y, GLsizei width, GLsizei height)
//   역할: NDC를 Window Space로 매핑할 Viewport 영역을 설정.
//   x = Viewport 좌측 하단 X 좌표(Pixel).
//   y = Viewport 좌측 하단 Y 좌표(Pixel).
//   width = Viewport 가로 크기(Pixel).
//   height = Viewport 세로 크기(Pixel).
//   반환값: 없음(void).
//   주의: Window의 논리적 크기가 아닌 Framebuffer 크기를 사용하는 것이 일반적이다.
//     Resize 시 갱신한다. width와 height는 음수가 될 수 없다.
//     Projection Matrix나 Framebuffer 자체의 크기를 변경하지 않는다.
//   예: glViewport(0, 0, app.width, app.height);

```

### `glUseProgram(GLuint program)`
```
// glUseProgram(GLuint program)
//   역할: 렌더링에 사용할 Shader Program을 현재 상태로 설정.
//   program = 성공적으로 Link된 Program ID. 0은 현재 Program 해제.
//   반환값: 없음(void).
//   주의: glProgramUniform* 계열은 Program 활성화 없이 사용할 수 있다.
//     A3의 일반적인 Draw Call에는 해당 Program을 활성화해야 한다.
//   예: glUseProgram(program.id);

```

### `glDepthRange(GLdouble nearVal, GLdouble farVal)`
```
// glDepthRange(GLdouble nearVal, GLdouble farVal)
//   역할: NDC Z 좌표를 Window Depth 범위로 매핑.
//   nearVal = 가까운 NDC 깊이에 대응하는 Window Depth.
//   farVal = 먼 NDC 깊이에 대응하는 Window Depth.
//   반환값: 없음(void).
//   주의: 기본 OpenGL 규약에서 NDC Z 범위는 [-1, 1]이다.
//     두 인수는 [0, 1]로 제한되며 기본값은 0, 1이다.
//     Projection의 Near/Far Plane을 설정하는 함수가 아니다.
//     A3에서는 별도로 호출하지 않아도 된다.
//   예: glDepthRange(0.0, 1.0);

```

### `glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices)`
```
// glDrawElements(GLenum mode, GLsizei count, GLenum type, const void* indices)
//   역할: 인덱스 데이터를 이용하여 Primitive를 렌더링.
//   mode = Primitive 종류. 예: GL_TRIANGLES.
//   count = 사용할 인덱스 개수(삼각형 개수가 아님).
//   type = 인덱스 자료형. GL_UNSIGNED_BYTE / GL_UNSIGNED_SHORT / GL_UNSIGNED_INT.
//   indices = EBO 내부의 시작 바이트 Offset(Core Profile).
//   반환값: 없음(void).
//   주의: 올바른 VAO 및 EBO 연결과 Shader Program이 필요하다.
//     A2에서 구현한 drawObject()에 관련된 기존 렌더링 API이다.
//   예: glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, nullptr);

```


## 2. GLM API — 2D Transform

GLM은 CPU 측 수학 라이브러리이며 OpenGL 객체나 Uniform을 직접 변경하지 않는다. 아래 함수 원형은 학습용으로 float 기반 타입에 한정하여 표현했다(실제 GLM은 템플릿 오버로드를 제공한다).

```cpp
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/glm.hpp>
#include <glm/gtx/matrix_transform_2d.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
```

`GLM_ENABLE_EXPERIMENTAL`은 필요한 버전에서 GLM 헤더보다 먼저 정의한다. GTX 2D 확장 기능을 사용하지 않으려면 mat3를 직접 구성하거나 mat4 기반 함수를 사용한다.

### `glm::vec2(float x, float y)`
```
// glm::vec2(float x, float y)
//   역할: 2차원 float 벡터를 생성.
//   x = X 성분.
//   y = Y 성분.
//   반환값: glm::vec2 객체(생성자에는 반환형이 없음).
//   주의: 위치와 방향 벡터를 구분한다.
//     2D 위치 또는 방향 벡터로 사용한다.
//   예: glm::vec2 v(1.f, 0.f);

```

### `glm::vec3(float x, float y, float z)`
```
// glm::vec3(float x, float y, float z)
//   역할: 3차원 float 벡터를 생성.
//   x = X 성분.
//   y = Y 성분.
//   z = Z 성분.
//   반환값: glm::vec3 객체(생성자에는 반환형이 없음).
//   주의: 위치와 방향 벡터를 구분한다.
//     2D 동차 좌표의 마지막 성분은 위치 1, 방향 0으로 사용할 수 있다.
//   예: glm::vec3 v(1.f, 0.f, 0.f);

```

### `glm::vec4(float x, float y, float z, float w)`
```
// glm::vec4(float x, float y, float z, float w)
//   역할: 4차원 float 벡터를 생성.
//   x = X 성분.
//   y = Y 성분.
//   z = Z 성분.
//   w = W 성분.
//   반환값: glm::vec4 객체(생성자에는 반환형이 없음).
//   주의: 위치와 방향 벡터를 구분한다.
//     3D 동차 좌표 또는 Clip Space 좌표에 사용할 수 있다.
//   예: glm::vec4 v(1.f, 0.f, 0.f, 0.f);

```

### `glm::mat3(float scalar)`
```
// glm::mat3(float scalar)
//   역할: 3×3 행렬을 생성.
//   scalar = 주대각선 성분의 초기값. 나머지 성분은 0.
//   반환값: glm::mat3 객체(생성자에는 반환형이 없음).
//   주의: 1.f는 단위행렬, 0.f는 영행렬을 생성한다.
//     행렬의 성분 접근은 m[column][row] 순서이다.
//   예: glm::mat3 I(1.f);

```

### `glm::mat4(float scalar)`
```
// glm::mat4(float scalar)
//   역할: 4×4 행렬을 생성.
//   scalar = 주대각선 성분의 초기값. 나머지 성분은 0.
//   반환값: glm::mat4 객체(생성자에는 반환형이 없음).
//   주의: 1.f는 단위행렬, 0.f는 영행렬을 생성한다.
//     행렬의 성분 접근은 m[column][row] 순서이다.
//   예: glm::mat4 I(1.f);

```

### `glm::translate(const glm::mat3& m, const glm::vec2& v)`
```
// glm::translate(const glm::mat3& m, const glm::vec2& v)
//   역할: 기존 행렬에 2D 이동 행렬을 오른쪽에서 곱한다.
//   m = 기존 행렬.
//   v = 각 축의 이동 거리.
//   반환값: m * T 형태의 glm::mat3 행렬.
//   주의: 기존 m을 직접 수정하지 않는다. 순수 변환 행렬은 단위행렬을 전달한다.
//     역이동은 이동 벡터의 부호를 반전한다.
//     mat3 오버로드는 GTX matrix_transform_2d 확장이 필요하다.
//   예: glm::mat3 T = glm::translate(glm::mat3(1.f), glm::vec2(2.f, 3.f));

```

### `glm::rotate(const glm::mat3& m, float angle)`
```
// glm::rotate(const glm::mat3& m, float angle)
//   역할: 기존 행렬에 2D 회전 행렬을 오른쪽에서 곱한다.
//   m = 기존 행렬.
//   angle = 회전각(Radian).
//   반환값: m * R 형태의 glm::mat3 행렬.
//   주의: 기존 m을 직접 수정하지 않는다. 순수 변환 행렬은 단위행렬을 전달한다.
//     순수 회전의 역행렬은 각도의 부호를 반전한다.
//     mat3 오버로드는 GTX matrix_transform_2d 확장이 필요하다.
//   예: glm::mat3 R = glm::rotate(glm::mat3(1.f), glm::radians(45.f));

```

### `glm::scale(const glm::mat3& m, const glm::vec2& v)`
```
// glm::scale(const glm::mat3& m, const glm::vec2& v)
//   역할: 기존 행렬에 2D 크기 변환 행렬을 오른쪽에서 곱한다.
//   m = 기존 행렬.
//   v = 각 축의 크기 배율.
//   반환값: m * S 형태의 glm::mat3 행렬.
//   주의: 기존 m을 직접 수정하지 않는다. 순수 변환 행렬은 단위행렬을 전달한다.
//     배율 1은 유지, 0은 축을 붕괴시키고 음수는 축 방향을 반전한다.
//     mat3 오버로드는 GTX matrix_transform_2d 확장이 필요하다.
//   예: glm::mat3 S = glm::scale(glm::mat3(1.f), glm::vec2(2.f, 3.f));

```

### `glm::translate(const glm::mat4& m, const glm::vec3& v)`
```
// glm::translate(const glm::mat4& m, const glm::vec3& v)
//   역할: 기존 행렬에 3D 이동 행렬을 오른쪽에서 곱한다.
//   m = 기존 행렬.
//   v = 각 축의 이동 거리.
//   반환값: m * T 형태의 glm::mat4 행렬.
//   주의: 기존 m을 직접 수정하지 않는다. 순수 변환 행렬은 단위행렬을 전달한다.
//     역이동은 이동 벡터의 부호를 반전한다.
//     mat4 오버로드는 일반 matrix_transform 헤더를 사용한다.
//   예: glm::mat4 T = glm::translate(glm::mat4(1.f), glm::vec3(2.f, 3.f, 0.f));

```

### `glm::rotate(const glm::mat4& m, float angle, const glm::vec3& axis)`
```
// glm::rotate(const glm::mat4& m, float angle, const glm::vec3& axis)
//   역할: 기존 행렬에 3D 회전 행렬을 오른쪽에서 곱한다.
//   m = 기존 행렬.
//   angle = 회전각(Radian).
//   axis = 회전축 방향 벡터.
//   반환값: m * R 형태의 glm::mat4 행렬.
//   주의: 기존 m을 직접 수정하지 않는다. 순수 변환 행렬은 단위행렬을 전달한다.
//     순수 회전의 역행렬은 각도의 부호를 반전한다.
//     mat4 오버로드는 일반 matrix_transform 헤더를 사용한다.
//     XY 평면 회전은 Z축 (0, 0, 1)을 사용하며 영벡터 축은 피한다.
//   예: glm::mat4 R = glm::rotate(glm::mat4(1.f), glm::radians(45.f), glm::vec3(0.f, 0.f, 1.f));

```

### `glm::scale(const glm::mat4& m, const glm::vec3& v)`
```
// glm::scale(const glm::mat4& m, const glm::vec3& v)
//   역할: 기존 행렬에 3D 크기 변환 행렬을 오른쪽에서 곱한다.
//   m = 기존 행렬.
//   v = 각 축의 크기 배율.
//   반환값: m * S 형태의 glm::mat4 행렬.
//   주의: 기존 m을 직접 수정하지 않는다. 순수 변환 행렬은 단위행렬을 전달한다.
//     배율 1은 유지, 0은 축을 붕괴시키고 음수는 축 방향을 반전한다.
//     mat4 오버로드는 일반 matrix_transform 헤더를 사용한다.
//   예: glm::mat4 S = glm::scale(glm::mat4(1.f), glm::vec3(2.f, 3.f, 1.f));

```

### `glm::inverse(const glm::mat3& m)`
```
// glm::inverse(const glm::mat3& m)
//   역할: 입력 행렬의 역행렬을 계산.
//   m = 대상 행렬.
//   반환값: 입력과 동일한 행렬 타입.
//   주의: 행렬식이 0인 행렬에는 유효한 역행렬이 없다.
//     mat4 등 다른 행렬 타입에도 대응하는 오버로드가 있다.
//   예: glm::mat3 V = glm::inverse(T * R);

```

### `glm::transpose(const glm::mat3& m)`
```
// glm::transpose(const glm::mat3& m)
//   역할: 입력 행렬의 행과 열을 교환.
//   m = 대상 행렬.
//   반환값: 전치된 행렬.
//   주의: 순수 직교 회전 행렬에서만 역행렬과 전치행렬이 같다는 성질을 사용할 수 있다.
//     mat4 등 다른 행렬 타입에도 대응하는 오버로드가 있다.
//   예: glm::mat3 inverseR = glm::transpose(R);

```

### `glm::determinant(const glm::mat3& m)`
```
// glm::determinant(const glm::mat3& m)
//   역할: 입력 행렬의 행렬식을 계산.
//   m = 대상 행렬.
//   반환값: float 형태의 행렬식.
//   주의: 행렬식 0은 특이 행렬을 의미한다. 부동소수점 오차에 주의한다.
//     mat4 등 다른 행렬 타입에도 대응하는 오버로드가 있다.
//   예: float det = glm::determinant(R);

```


## 3. GLM API — Camera / Projection / 좌표 변환

### `glm::ortho(float left, float right, float bottom, float top, float zNear, float zFar)`
```
// glm::ortho(float left, float right, float bottom, float top, float zNear, float zFar)
//   역할: 직교 투영(Orthographic Projection) 행렬을 생성.
//   left / right = 카메라 공간의 좌우 경계.
//   bottom / top = 카메라 공간의 하단 및 상단 경계.
//   zNear / zFar = 가까운 및 먼 깊이 평면에 대한 거리 매개변수.
//   반환값: glm::mat4 형태의 Projection Matrix.
//   주의: A3의 mat3 scaling과 달리 4×4 행렬을 반환한다.
//     기본 GLM 설정은 OpenGL의 우수 좌표계 및 NDC Z [-1, 1] 규약을 사용한다.
//     GLM_FORCE_LEFT_HANDED / GLM_FORCE_DEPTH_ZERO_TO_ONE 설정에 따라 달라진다.
//     경계 쌍의 차이가 0이면 안 된다. 기본 2D 예시는 Z=0을 가시 범위에 포함한다.
//   예: glm::mat4 P = glm::ortho(-width/2.f, width/2.f,
//                                -height/2.f, height/2.f, -1.f, 1.f);

```

### `glm::lookAt(const glm::vec3& eye, const glm::vec3& center, const glm::vec3& up)`
```
// glm::lookAt(const glm::vec3& eye, const glm::vec3& center, const glm::vec3& up)
//   역할: 카메라의 위치와 바라보는 방향으로 View Matrix를 생성.
//   eye = World Space에서 카메라 위치.
//   center = 카메라가 바라보는 World Space의 지점(방향 벡터 자체가 아님).
//   up = 카메라의 위쪽을 결정하는 기준 방향 벡터.
//   반환값: glm::mat4 형태의 World-to-View Matrix.
//   주의: eye와 center는 같으면 안 된다. up은 시선과 평행하면 안 된다.
//     기본 우수 좌표계에서는 카메라가 View Space의 -Z 방향을 바라본다.
//     A3에서는 mat3 역이동·역회전 방식이 더 직접적이다.
//   예: glm::vec3 eye(3.f, 2.f, 0.f);
//       glm::mat4 V = glm::lookAt(eye, eye + glm::vec3(0.f, 0.f, -1.f),
//                                glm::vec3(-sinAngle, cosAngle, 0.f));

```

### `glm::perspective(float fovy, float aspect, float zNear, float zFar)`
```
// glm::perspective(float fovy, float aspect, float zNear, float zFar)
//   역할: 원근 투영(Perspective Projection) 행렬을 생성.
//   fovy = 수직 시야각(Radian).
//   aspect = 가로 / 세로 비율.
//   zNear / zFar = 가까운 및 먼 평면 거리.
//   반환값: glm::mat4 형태의 Projection Matrix.
//   주의: A3의 직교 투영에는 사용하지 않는 3D 확장 학습용 함수이다.
//     0 < fovy < pi, aspect > 0, 0 < zNear < zFar 조건을 지킨다.
//   예: glm::mat4 P = glm::perspective(glm::radians(60.f), aspect, 0.1f, 100.f);

```

### `glm::project(const glm::vec3& obj, const glm::mat4& model, const glm::mat4& proj, const glm::vec4& viewport)`
```
// glm::project(const glm::vec3& obj, const glm::mat4& model, const glm::mat4& proj, const glm::vec4& viewport)
//   역할: Object Space 좌표를 Window Space로 변환.
//   obj = 변환할 좌표.
//   model = Object-to-View 행렬(일반적으로 V * M).
//   proj = Projection Matrix.
//   viewport = (x, y, width, height).
//   반환값: glm::vec3 형태의 Window Space 좌표.
//   주의: mat4 기반 확장 기능이다. 기본 OpenGL 깊이 규약을 가정한다.
//     model에 V만 전달하면 World Space와 Window Space 사이를 변환한다.
//     unProject에는 Window Depth 값과 역변환 가능한 행렬이 필요하다.
//     GLFW 커서 좌표는 좌상단 기준이며 논리적 좌표이므로 Framebuffer 픽셀 및 Y축 변환에 주의한다.
//   예: glm::vec3 result = glm::project(point, V * M, P, glm::vec4(0, 0, width, height));

```

### `glm::unProject(const glm::vec3& win, const glm::mat4& model, const glm::mat4& proj, const glm::vec4& viewport)`
```
// glm::unProject(const glm::vec3& win, const glm::mat4& model, const glm::mat4& proj, const glm::vec4& viewport)
//   역할: Window Space 좌표를 Object Space로 역변환.
//   win = 변환할 좌표.
//   model = Object-to-View 행렬(일반적으로 V * M).
//   proj = Projection Matrix.
//   viewport = (x, y, width, height).
//   반환값: glm::vec3 형태의 Object Space 좌표.
//   주의: mat4 기반 확장 기능이다. 기본 OpenGL 깊이 규약을 가정한다.
//     model에 V만 전달하면 World Space와 Window Space 사이를 변환한다.
//     unProject에는 Window Depth 값과 역변환 가능한 행렬이 필요하다.
//     GLFW 커서 좌표는 좌상단 기준이며 논리적 좌표이므로 Framebuffer 픽셀 및 Y축 변환에 주의한다.
//   예: glm::vec3 result = glm::unProject(point, V * M, P, glm::vec4(0, 0, width, height));

```


## 4. GLM API — 벡터 / 각도 / 데이터 접근

### `glm::radians(float degrees)`
```
// glm::radians(float degrees)
//   역할: Degree를 Radian으로 변환.
//   degrees = Degree 각도.
//   반환값: float 형태의 Radian 각도.
//   주의: 회전 함수에 Degree를 그대로 전달하지 않는다.
//   예: float angle = glm::radians(45.f);

```

### `glm::degrees(float radians)`
```
// glm::degrees(float radians)
//   역할: Radian을 Degree로 변환.
//   radians = Radian 각도.
//   반환값: float 형태의 Degree 각도.
//   주의: 표시 또는 디버깅에 활용할 수 있다.
//   예: float degree = glm::degrees(c.angle);

```

### `glm::sin(float angle)`
```
// glm::sin(float angle)
//   역할: 사인값을 계산.
//   angle = Radian 각도.
//   반환값: float 형태의 사인값.
//   주의: 카메라 방향 벡터의 성분을 계산할 수 있다.
//   예: float s = glm::sin(c.angle);

```

### `glm::cos(float angle)`
```
// glm::cos(float angle)
//   역할: 코사인값을 계산.
//   angle = Radian 각도.
//   반환값: float 형태의 코사인값.
//   주의: u = (cos, sin), v = (-sin, cos)로 표현할 수 있다.
//   예: float co = glm::cos(c.angle);

```

### `glm::dot(const glm::vec2& x, const glm::vec2& y)`
```
// glm::dot(const glm::vec2& x, const glm::vec2& y)
//   역할: 두 벡터의 내적을 계산.
//   x / y = 대상 벡터.
//   반환값: float 형태의 내적.
//   주의: 단위 기저와의 내적은 해당 축 방향의 좌표를 구하는 데 활용된다.
//   예: float tx = -glm::dot(u, cameraPosition);

```

### `glm::length(const glm::vec2& v)`
```
// glm::length(const glm::vec2& v)
//   역할: 벡터의 길이를 계산.
//   v = 대상 벡터.
//   반환값: float 형태의 길이.
//   주의: 정규화 여부를 확인하거나 이동 거리를 구할 수 있다.
//   예: float len = glm::length(v);

```

### `glm::normalize(const glm::vec2& v)`
```
// glm::normalize(const glm::vec2& v)
//   역할: 벡터를 단위벡터로 정규화.
//   v = 대상 벡터.
//   반환값: glm::vec2 형태의 단위벡터.
//   주의: 길이가 0인 벡터에는 사용하지 않는다.
//   예: glm::vec2 direction = glm::normalize(v);

```

### `glm::clamp(float x, float minVal, float maxVal)`
```
// glm::clamp(float x, float minVal, float maxVal)
//   역할: 값을 지정된 범위로 제한.
//   x = 대상 값.
//   minVal / maxVal = 하한 및 상한.
//   반환값: 제한된 float 값.
//   주의: minVal <= maxVal 조건을 지킨다.
//   예: c.height = glm::clamp(c.height, 2.f, 20.f);

```

### `glm::value_ptr(const glm::mat3& m)`
```
// glm::value_ptr(const glm::mat3& m)
//   역할: 행렬 데이터의 시작 주소를 반환.
//   m = 대상 행렬.
//   반환값: const float* 형태의 포인터.
//   주의: <glm/gtc/type_ptr.hpp> 필요. 일반적인 packed mat3의 Column-major 데이터를 전달한다.
//     정렬된 타입의 패딩과 임시 객체의 수명에 주의한다. mat4 등도 지원한다.
//   예: glProgramUniformMatrix3fv(program, location, 1, GL_FALSE, glm::value_ptr(V));

```

## 5. GLFW API — Input / Framebuffer / Render Loop

과제의 App 래퍼를 직접 구현할 때 관련되는 API이다. App 내부 소스는 확인하지 않았으므로 실제 내부 구현과 동일하다고 가정하지 않는다.

### `glfwGetKey(GLFWwindow* window, int key)`
```
// glfwGetKey(GLFWwindow* window, int key)
//   역할: 지정한 키의 마지막으로 보고된 상태를 조회.
//   window = 대상 Window.
//   key = GLFW_KEY_* 키 코드.
//   반환값: GLFW_PRESS 또는 GLFW_RELEASE.
//   주의: GLFW_REPEAT를 반환하는 함수가 아니다. 이벤트 처리로 상태가 갱신된다.
//     일반적인 pressed 동작은 이전 프레임과 현재 프레임의 상태를 비교한다.
//   예: if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) c.position.y += speed * dt;

```

### `glfwGetTime()`
```
// glfwGetTime()
//   역할: GLFW 타이머의 현재 시간을 초 단위로 조회.
//   매개변수: 없음.
//   반환값: double 형태의 시간(초).
//   주의: Delta Time 자체를 반환하지 않는다. 이전 시간과의 차이를 계산한다.
//   예: double now = glfwGetTime();
//       double dt = now - previousTime;

```

### `glfwGetFramebufferSize(GLFWwindow* window, int* width, int* height)`
```
// glfwGetFramebufferSize(GLFWwindow* window, int* width, int* height)
//   역할: Framebuffer의 실제 픽셀 크기를 조회.
//   window = 대상 Window.
//   width / height = 결과를 저장할 int 변수 주소.
//   반환값: 없음(void).
//   주의: HiDPI 환경에서는 Window의 논리 크기와 다를 수 있다.
//     최소화 등으로 크기가 0이면 Aspect 계산을 건너뛴다.
//   예: glfwGetFramebufferSize(window, &width, &height);

```

### `glfwGetWindowSize(GLFWwindow* window, int* width, int* height)`
```
// glfwGetWindowSize(GLFWwindow* window, int* width, int* height)
//   역할: Window 콘텐츠 영역의 논리적 크기를 조회.
//   window = 대상 Window.
//   width / height = 결과를 저장할 int 변수 주소.
//   반환값: 없음(void).
//   주의: 픽셀 기반 glViewport에는 Framebuffer 크기를 사용하는 것이 일반적이다.
//   예: glfwGetWindowSize(window, &windowWidth, &windowHeight);

```

### `glfwSetFramebufferSizeCallback(GLFWwindow* window, GLFWframebuffersizefun callback)`
```
// glfwSetFramebufferSizeCallback(GLFWwindow* window, GLFWframebuffersizefun callback)
//   역할: Framebuffer 크기 변경 Callback을 등록.
//   window = 대상 Window.
//   callback = void(GLFWwindow*, int, int) 형태의 함수 포인터.
//   반환값: 이전 Callback 또는 nullptr.
//   주의: Callback 등록 자체는 Viewport를 변경하지 않는다.
//     A3는 매 프레임 app.width / app.height를 사용하므로 필수는 아니다.
//   예: glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);

```

### `glfwPollEvents()`
```
// glfwPollEvents()
//   역할: 대기 중인 Window 및 입력 이벤트를 처리.
//   매개변수: 없음.
//   반환값: 없음(void).
//   주의: 일반적으로 메인 스레드에서 프레임마다 호출한다.
//   예: glfwPollEvents();

```

### `glfwSwapBuffers(GLFWwindow* window)`
```
// glfwSwapBuffers(GLFWwindow* window)
//   역할: 지정한 Window의 Front/Back Buffer를 교환.
//   window = 대상 Window.
//   반환값: 없음(void).
//   주의: Double-buffered Window의 프레임 표시를 위해 사용한다.
//   예: glfwSwapBuffers(window);

```

### `glfwWindowShouldClose(GLFWwindow* window)`
```
// glfwWindowShouldClose(GLFWwindow* window)
//   역할: Window의 종료 요청 플래그를 조회.
//   window = 대상 Window.
//   반환값: int 형태의 GLFW_TRUE 또는 GLFW_FALSE.
//   주의: 조회만 하며 Window를 실제로 파괴하지 않는다.
//   예: while (!glfwWindowShouldClose(window)) { /* Render */ }

```

## 6. GLSL — Vertex Shader (A3.6)

아래 항목은 C++ 함수가 아닌 GLSL 타입 생성자 및 내장 변수이다.


### `vec3(vec2 xy, float z)`
```
// vec3(vec2 xy, float z)
//   역할: vec2와 float을 결합해 3성분 벡터를 생성.
//   xy = 첫 두 성분.
//   z = 마지막 성분.
//   반환값: vec3 값.
//   주의: A3의 2D 동차 좌표에서는 마지막 성분을 위치 1, 방향 0으로 사용한다.
//   예: vec3 p = vec3(aPosition, 1.0);

```

### `vec4(vec2 xy, float z, float w)`
```
// vec4(vec2 xy, float z, float w)
//   역할: 4성분 벡터 생성.
//   xy = X, Y 성분.
//   z = Z 성분.
//   w = W 성분.
//   반환값: vec4 값.
//   주의: A3의 2D 직교 투영 결과는 z=0, w=1로 구성한다.
//   예: gl_Position = vec4(p.xy, 0.0, 1.0);

```

### `mat3`
```
// mat3
//   역할: 3×3 부동소수점 행렬 타입.
//   매개변수: 타입이므로 해당 없음.
//   반환값: 해당 없음.
//   주의: mat3 * vec3는 행렬-열벡터 곱이다.
//     P * V * M * p는 Model, View, Projection 순으로 적용된다.
//   예: uniform mat3 uView;

```

### `gl_Position`
```
// gl_Position
//   역할: Vertex Shader가 기록하는 Clip Space 위치 내장 출력 변수.
//   매개변수: 없음(함수가 아님).
//   반환값: 없음. 자료형은 vec4.
//   주의: NDC가 아니라 Perspective Division 이전의 Clip Space 좌표이다.
//     A3는 w=1이므로 Clip Space와 NDC의 XY 수치가 동일하다.
//   예: gl_Position = vec4(p.xy, 0.0, 1.0);

```
