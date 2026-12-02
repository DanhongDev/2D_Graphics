# Coordinates System: Wiki & OpenGL API

> **범위**: 2D Graphics Pipeline에 따른 Model, Camera(View), NDC, Viewport Transformation
> **관련 예제**: 

## 2D Graphics Pipeline: Coordinate Systems

![[Pipeline.png]]

- Model Coordinates: 각 모델이 독자적으로 사용하는 좌표계
- World Coordinates: 모델을 여러 객체로 배치하는 공통 좌표계
- Camera(view) Coordinates: 카메라 시점에서 장면을 표현하는 좌표계
- NDC: 중심이 원점이고 한 변 길이가 2인 표정 정사각형($[-1, 1] \times [-1,1]$) 좌표계

>[!note] Model -> World -> View -> NDC -> Windows 순서의 좌표 변환을 기억

## Model System
### (1/4)

![[1.png]]

- 삼각형 메쉬 등의 기하 데이터는 모델 자체의 좌표계에서 정의된다.
- 가장 단순한 경우 모델 좌표계와 월드 좌표계가 일치할 수 있다.
- 그림은 모델 공간의 작은 객체가 원점 부근에 놓은 모습
>[!note] 모델 메쉬를 재사용하려면 정점을 바꾸기 보다 **모델 변환 행렬**을 바꾸는 편이 일반적

### (2/4)

![[2.png]]

- 월드 장면을 만들 때 모델을 하나 이상 instantiate object를 배치한다.
- 모델 instance의 크기, 방향, 위치를 정하기 위해 **변환 행렬**이 필요하다.
- 이를 **모델 변환**, **모델->객체 변환** 또는 **모델->월드 변환**이라고 부른다.
>[!note] 하나의 메쉬를 여러 위치에 배치하더라도 같은 정점 버퍼를 공유할 수 있다.

### (3/4)

![[3.png]]

- Model은 자신의 좌표계에서 기하학적 속성을 정의한다.
- 객체는 모델을 월드 좌표계에 배치한 한 개의 instance이다.
- 하나의 모델로부터 여러 객체를 만들 수 있다.
- 그림의 M<sub>1</sub>, M<sub>2</sub>, M<sub>3</sub>는 각 객체에 서로 다른 변환을 적용

### (4/4)

![[4.png]]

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

![[Camera_Specs.png]]


- 2D 카메라는 월드 좌표계 안의 방향을 가진 직사각형 영역으로 모델링한다.
- 이를 월드를 들여다보는 창(window)으로 생각할 수 있다.
- Camera Specs: 중심 $C^w = (C_x, C_y)$, 오른쪽 단위 방향 $\vec{u}$, 위쪽 단위 방향 $\vec{v}$, 너비 W, 높이 H

>[!note] 그림 하단의 $O, \vec{i}, \vec{j}$는 월드 좌표계이다.

- $\vec{u}$와 $\vec{v}$는 각각 단위 길이여야 한다. $|\vec{u}|=|\vec{v}|=1$
- 둘은 직교해야 한다. $\vec{u} \cdot \vec{v}=0$
- 두 기저벡터의 행렬식이 양수가 되어야 한다.

### Camera Motion

- 카메라의 중심과 방향, 크기 정보는 **월드 좌표계**에서 정의된다.
- Translate: $C^w \leftarrow C^w + \vec{t}$
- Rotate: $\vec{u} \leftarrow R_{\theta^\circ}\vec{i},\vec{v} \leftarrow R_{\theta^\circ}\vec{j}$
- Zoom: $W \leftarrow \beta W,H \leftarrow \beta H$

### Camera(View) Coordinate System

![[Camera_Coordinate_System.png]]

- 뷰포트에 보이는 이미지는 카메라 창 내부에 있는 월드 장면의 일부이다.
- 월드에서 기울어져 있는 카메라 창을 카메라 기준의 축 정렬 직사각형으로 바꾸면 계산이 쉬워진다.
- 카메라 창 밖의 물체는 컬링, 클리핑, 시저 등의 과정으로 제거되거나 표시되지 않는다.

>[!note] 물체를 실제로 움직이지 않고 좌표계를 바꾸어 카메라를 원점에 둔 것처럼 계산한다.

- 카메라 좌표계에서는 카메라 창의 중심이 원점이 된다 $C^v = (0,0)$
- 월드에서의 오른쪽 방향 $\vec{u}$는 뷰 좌표계의 $(1,0)$에 대응한다.
- 월드에서의 위쪽 방향 $\vec{v}$는 뷰 좌표계의 $(0,1)$에 대응한다.

>[!note] 모든 물체의 좌표를 카메라의 두 축에 투영하고 카메라 중심만큼 빼는 과정이다.

### World-to-Camera Transformation

#### (1/4)

![[World-to-Camera_Transform_1.png]]

- World system의 객체를 Camera sytem으로 변환한다.
- 이 변환을 통해 카메라 시점에서 보이는 장면을 정의한다.
- 그림은 회전된 월드의 카메라 창을 표준 축 정렬 영역으로 대응시킨다.
>[!note] 실제로 카메라가 움직이면 배경 객체들이 반대 방향으로 움직이는 것처럼 보인다.

#### (2/4)

![[World-to-Camera_Transform_2.png]]

- 월드의 카메라 중심 $C^W$를 카메라 좌표계 원점 $(0,0)$으로 옮긴다.
- 카메라 방향 $\vec{u},\vec{v}$를 각각 표준 $x$축 $(1,0)$과 $y$축 $(0,1)$로 옮긴다.
- 결과적으로 카메라 창이 축 정렬된 상태가 된다.
#### (3/4)

![[World-to-Camera_Transform_3.png]]

- 뷰 변환 행렬을 바로 구하기보다 카메라 -> **월드 변환부터 구하는 것이 쉽다.**
- 카메라 -> 월드 행렬은 표준 카메라 창을 월드의 회전된 카메라 창으로 보낸다.
- 두 행렬은 서로 역행렬 관계다. $M_{cam} = M^{-1}_{view}$

#### +Camera-to-World Transformation

![[Camera-to-World_Transform.png]]

- 카메라 좌표계를 월드 좌표계로 보내는 행렬이다.
- 카메라 오른쪽 벡터 $\vec{u}=(u_x,u_y)$, 위쪽 벡터 $\vec{v}=(v_x,v_y)$, 중심 $C=(Cx,Cy)$을 사용한다.
- $$ M_{\text{cam}} = \begin{bmatrix} u_x & v_x & C_x \\ u_y & v_y & C_y \\ 0 & 0 & 1 \end{bmatrix} $$
- $M_{cam}=M_{view}^{-1}$이다.

#### (4/4)

![[World-to-Camera_Transform_4.png]]

- $M_{view}$는 $M_{cam}$(Camera-to-World 행렬)의 역행렬이다.
- 직교 단위 방향 $\vec{u}$와 $\vec{v}$를 사용하면 $$M_{view} = M_{cam}^{-1} = \begin{bmatrix} u_{\hat{\imath}} & u_{\hat{\jmath}} & -\hat{u} \cdot C \\ v_{\hat{\imath}} & v_{\hat{\jmath}} & -\hat{v} \cdot C \\ 0 & 0 & 1 \end{bmatrix} $$
- 각 행은 월드 위치에서 카메라 위치를 뺀 벡터를 카메라의 오른쪽, 위쪽 축으로 투영한다.

#### Example

$C^w = (2,-3)$, $\hat{u}=(0,-1)$, $\hat{v}=(1,0)$ 에서
월드 좌표계위의 점 $P_0^w=(3,-2)$, $P_1^w=(2,-4)$, $P_2^w=(3,-3)$을 카메라 좌표로 옮긴다.

![[Model-to-Camera_Example1.png]]

![[Model-to-Camera_Example2.png]]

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

![[Camera-to-NDC_1.png]]

- 카메라 좌표계에서 보이는 창은 원점 중심의 너비 W, 높이 H인 축 정렬 직사각형이다.
- 이를 원점 중심의 너비 2, 높이 2인 표준 NDC 정사각형으로 보낸다.
- 필요한 비율은 $x = 2/W$, $y = 2/H$이다.

#### (3/3)

##### $$ \mathrm{M}_{NDC} = \mathrm{H}_{\left\langle \frac{2}{W}, \frac{2}{H} \right\rangle} = \begin{bmatrix} 2/W & 0 & 0 \\ 0 & 2/H & 0 \\ 0 & 0 & 1 \end{bmatrix} $$

![[Camera-to-NDC_2.png]]

- 원점 중심의 카메라 창(WxH)을 표준 NDC 영역(2x2)으로 변환한다.

### World-to-NDC Transform

#### (1/2)

- $M_{view}$(World -> View)와 $M_{NDC}$(View -> NDC)를 합성한다.
- $M_{W \rightarrow NDC} = M_{NDC} \cdot M_{View}$이다.
- 이 행렬은 월드의 회전된 카메라 창을 NDC의 표준 정사각형으로 대응시킨다.

#### (2/2)

![[World-to-NDC.png]]

- World 공간에서 회전된 카메라 창을 View 변환으로 축 정렬한 다음 NDC로 정규화하는 과정을 보여준다.
- $M_{view}$는 원점과 기저 방향을 맞추고, $M_{NDC}$는 너비와 높이를 2로 맞춘다.

### Viewing an Object: Model-to-NDC Transform

#### (1/3)

- Model Coordinate를 곧바로 NDC로 보내려면  Model -> World, World-> View, View -> NDC 변환을 모두 결합
- $M_{M \rightarrow NDC} = M_{V \rightarrow NDC} \cdot M_{W \rightarrow V} \cdot M_{M \rightarrow W}$

#### (2/3)

![[Model-to-NDC.png]]

- Model 공간의 물체를 World 공간에 배치하고 Camera 시점으로 변환한 뒤 표준 NDC 영역에 옮기는 과정
- 각 변환의 기능: $M_M$은 객체 배치, $M_{view}$는 카메라 기준화, $M_{NDC}$는 화면 영역의 정규화

#### (3/3)

- $M_{M \rightarrow NDC} = M_{NDC} \cdot M_{view} \cdot M_{model}$
- 이 행렬을 **Vertex Shader**에 전달한다.
- **Vertex Shader**는 모델 좌표의 정점을 변환해 클립 공간/NDC에 대응되는 좌표를 만든다.
- 이후 단게가 Rasterizer하고 색상을 계산해 객체를 그린다.

### WYSIWYG(What you see is Whay you get)

#### (1/2)

![[WYSIWYG.png]]

- 카메라에서 본 비율과 실제 표시되는 화면 비율이 일치하는 상태를 의미
- 왜곡 없는 표시를 위해 카메라 창과 뷰포트의 가로세로 비율을 같게 해야 한다.
- 카메라 창의 종횡비는 $\alpha = W/H$이다.

#### (2/2)

- 먼저 퓨보트의 너비 $W_{vp}$와 높이 $H_{vp}$를 설정한 후, 같은 가로세로 비율을 갖도록 카메라창의 W와 H를 지정
- 핵심은 $W/H = W_{vp}/H_{vp}$이다.
- 하나의 축 크기를 고정하면 다른 축은 이 비율을 유지하도록 계산한다.

## 전체 과정

![[Total_TransformFlow.png]]

- Model 좌표에서 시작해 $M_{model} \rightarrow M_{view} \rightarrow M_{NDC} \rightarrow M_{viewport}$를 거쳐 화면 픽셀 위치로 도달하는 전체 흐름
- 최종적으로 창의 지정된 뷰포트 영역과 프레임버퍼에 결과가 기록된다.

---

# API

## Indentity Matrix
```cpp
glm::mat4 customeMatrix = glm::mat4(
	1.f, 0.f, 0.f, 0.f,
	0.f, 1.f, 0.f, 0.f,
	0.f, 0.f, 1.f, 0.f,
	0.f, 0.f, 0.f, 1.f
);
glm::mat4 indentity = glm::mat4(1.0f);
```

## Translation
```cpp
glm::translate(glm::mat4(1.f), glm::vec3(x,y,z));
```

## Scale
```cpp
glm::scale(glm::mat4(1.f), glm::vec3(x,y,z));
```

## Rotate
```cpp
glm::rotate(glm::mat4(1.f), glm::radians(angle), glm::vec3(x,y,z))
//angle은 radian
```

## MVP(ModelViewProjection)
```cpp
float cameraPosition, cameraTarget, upVector, radians(45.0);

glm::mat4 model = glm::mat4(1.f);
glm::mat4 view = glm::lookAt(cameraPosition, cameraTarget, upVector);
glm::mat4 projection = glm::perspective(radians(45.0), aspectRatio, nearPlane, farPlane);

glm::mat4 mvp = projection * view * model;

glm::mat4 transformPosition = mvp * vec4(position, 1.0);
```

## $M_{view}$이후 API 추가 예정...