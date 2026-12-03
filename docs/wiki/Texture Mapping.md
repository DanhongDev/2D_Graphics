# Texture Mapping: Wiki & OpenGL API

> **범위**: Texture Mapping, Texture & Texel, Texture Space, Texel Space, Texture Coordinates(UV), UV Interpolation, Texture-to-Texel Mapping, Texture Sampling, Texture Wrapping, Texture Blending
> **관련 예제**: 

## 핵심 개념
### **1. Texture 기본 용어**

| 용어/객체                   | 역할                                                              |
| ----------------------- | --------------------------------------------------------------- |
| Texture                 | 물체의 표면을 표현하기 위해 사용되는 이미지 등의 데이터. 색상, 법선, 깊이 등 다양한 정보를 저장할 수 있다. |
| Texture Mapping         | 물체의 표면에 Texture 데이터를 대응시키는 과정.                                  |
| Texel (Texture Element) | Texture를 구성하는 최소 데이터 단위.                                        |
| Pixel (Picture Element) | 화면이나 이미지에서 색상을 표현하는 기본 단위.                                      |
| Fragment                | Rasterization 과정에서 생성되는 데이터로, 화면에 기록될 후보이다.                     |
| Texture Coordinate (UV) | Texture에서 어느 위치를 참조할 것인지 나타내는 좌표.                               |
| Texture Space           | 일반적인 2D Texture에서 정규화된 0~1 좌표를 사용하는 공간.                         |
| Texel Space             | Texture의 실제 Texel 인덱스를 사용하는 공간.                                 |
| Texture Resolution      | Texture의 가로 및 세로 해상도(Width × Height).                           |
| Texture Sampling        | 지정된 Texture Coordinate를 기반으로 Texture의 값을 가져오는 과정.               |
| Interpolation           | 정점에 지정된 Texture Coordinate를 각 Fragment에 맞게 보간하는 과정.             |

### **2. OpenGL 객체 및 연결 구조**

| 용어/객체                     | 역할                                                                   |
| ------------------------- | -------------------------------------------------------------------- |
| Texture Object            | Texture 이미지 데이터, 저장 형식, Filtering, Wrapping 등의 상태를 관리하는 OpenGL 객체.   |
| Texture ID                | Texture Object를 식별하기 위한 고유한 이름(ID).                                  |
| Texture Target            | Texture 객체의 유형을 나타내는 값.                                              |
| Texture Unit              | Texture Object를 Shader에서 참조할 수 있도록 연결하는 Context의 바인딩 슬롯.             |
| Texture Unit Index        | Texture Unit을 식별하는 정수 번호(0, 1, 2, ...).                              |
| Texture Binding           | 특정 Texture Unit에 Texture Object를 연결하는 과정.                            |
| Sampler                   | GLSL에서 Texture Unit을 통해 Texture를 참조하고 샘플링하기 위한 특수 자료형.               |
| Sampler Uniform           | Shader Program에서 참조할 Texture Unit 번호를 저장하는 Uniform.                  |
| Sampler Object            | Texture Object와 독립적으로 Filtering, Wrapping 등의 샘플링 상태를 관리하는 OpenGL 객체. |
| Sampler Binding           | Texture Unit에 Sampler Object를 연결하는 과정. 연결 시 해당 객체의 샘플링 설정이 우선 적용된다.  |
| Uniform Location          | Shader Program 내부의 Uniform 변수를 API로 접근하기 위한 위치 값.                    |
| Active Texture Unit       | Legacy 방식에서 Texture 관련 바인딩 작업의 대상이 되는 현재 Texture Unit.               |
| DSA (Direct State Access) | 객체를 먼저 바인딩하지 않고 객체 ID를 직접 지정하여 설정하는 방식.                              |
## What is Texture Mapping?

### (1/3)

- 다각형 모델만으로 합성한 이미지는 실제 물체 표면의 복잡한 세부사항을 충분히 표현하기 어렵다.
- 실제 표면에는 마모와 흠집, 불규칙한 색상 변화, 돌·나무·흙 같은 재질의 특성이 존재한다.

### (2/3)

- Texture mapping은 단순한 다각형에 더 복잡한 물체처럼 보이는 외관을 부여하는 기술이다.
- 이미지·함수 또는 다른 데이터 원천을 이용해 표면의 위치마다 색상이 달라지도록 만든다.
- 3D 모델의 기하 복잡도를 늘리지 않고도 세부 표현을 추가할 수 있어 현재 GPU 그래픽스에서 널리 사용된다.

### (3/3)

- 표면에 상세 정보를 더하는 방법은 이미지, 함수, 여러 데이터 원천을 사용할 수 있다.
- 그 중 Image Mapping에 초점을 맞춘다.

## Texture & Polygonal Surface

![Image_Mapping](./Images/Image_Mapping.png)

- Texture Mapping은 **Texture**라는 이미지를 더 단순한 표면에 대응시키는 작업이다.
- 그림에서는 오리 이미지(Texture)와 다각형(Polygonal Surface)을 결합한다.
- 텍스처가 다각형 모양에 맞게 적용된 표면(Texture Mapped Surface)이 나온다.

> [!NOTE]
> 텍스처가 어떤 위치에 놓일지는 각 정점에 지정한 UV(텍스처 좌표)가 결정한다.

## Texture Images and Texels

- Texture Image는 여러 개의 이산적인 색상 표본으로 이루어진다.
- 각 색상 표본을Texel(**Tex**ture **El**ement)이라고 한다.
- 2의 거듭제곱 크기 이미지가 성능에 유리할 수 있다.
- 1D Texture는 선형 표면, 2D Texture는 삼각형 같은 평면 표면, 3D Texture는 체적 데이터

### Texel

![Texel](./Images/Texel.png)

- Texture Image에는 Texel의 위치를 식별하기 위한 별도 이산 좌표계(Texel Space)가 있다.
- 정수 좌표 쌍 $(S,T)$를 사용하고 왼쪽 아래를 원점으로 표시
- 그림의 이미지 너비와 높이는 $w$, $h$이며 특정 Texel은 예시로 $(27,12)$에 표시된다.
- 이미지 메모리를 C/C++에서 다루는 방식은 좌표 원점 또는 행 순서가 다를 수 있다.

> [!NOTE]
> 그래픽스용 Texture 좌표와 이미지 파일의 행 배열 방향을 혼동하면 이미지가 위아래로 뒤집힐 수 있다.

- Texture는 폭과 높이 뿐 아니라 각 Texel에 저장하는 데이터 형식도 지정해야 한다.
- 예: 16비트 or 24비트 RGB, 32비트 RGBA, 색 인덱스 기반 형식 등

### Texture Coordinates

![Texel_Coordinates](./Images/Texel_Coordinates.png)

- Texture Coordinates는 다각형의 각 정점에 지정
- 어느 이미지의 어느 위치가 다각형 표면의 어느 정점에 대응하는지 결정
- 따라서 Texture가 표면에서 표시되는 위치와 방향을 제어

> [!NOTE]
> 정점 위치가 같더라도 UV를 바꾸면 표면에 이미지가 늘어나거나 회전해 보일 수 있다.

### Texture Space

#### (1/2)

![Texture_Space](./Images/Texture_Space.png)

- Texture Coordinates는 **Normalized** Texture Space에서 지정한다.
- $s$는 왼쪽에서 오른쪽으로 증가하는 수평 축, $t$는 아래에서 위로 증가하는 수직 축이다.
- 기본 정규화 영역은 $(s,t) \in [0,1] \times [0,1]$이고 왼쪽 아래는 $(0,0)$, 오른쪽 위는 $(1,1)$이다.

### (2/2)

- 정수 Texel Coordinates와 달리 Texture Space는 0부터 1까지의 연속 좌표로 나타낸다.
- Texture Space는 이미지의 폭·높이가 달라져도 정점의 UV가 다시 계산할 필요가 없다.
- 같은 모델에 다른 해상도의 Texture Image를 사용하기 편리하다.

## Understanding Texture Coordinates

### (1/2)

![Understanding_Texture_Coordinates_1](./Images/Understanding_Texture_Coordinates_1.png)

- 왼쪽: Texture Space에 있는 원본 이미지, 오른쪽: 이미지 전체를 붙일 다각형 표면
- 네 꼭짓점에 $(0,0), (1,0), (0,1), (1,1)$같은 Texture Coordinates를 지정한다.

> [!NOTE]
> 두 삼각형으로 사각형을 그리더라도 서로 맞닿는 꼭짓점에 적절한 UV를 부여하면 하나의 이미지처럼 나타난다.

### (2/2)

![Understanding_Texture_Coordinates_2](./Images/Understanding_Texture_Coordinates_2.png)

- 이미지는 다각형의 형태에 맞게 늘어나거나 압축된다.
- Rasterizer는 각 Vertex의 UV를 보간하여 다각형 내부의 지점에 사용할 Texture Coordinates를 계산한다.
- 강의의 오리 그림은 표면의 가로·세로 비율이 달라지면 형태도 달라 보이는 사례이다.
- Rasterizer는 각 Vertex에 지정된 UV를 내부 지점까지 보간한다.
- 이렇게 구한 Fragment UV를 Texel Coordinates로 대응시키고 이미지에서 색상을 가져온다.
- 최종 색상은 Fragment Shader에서 이 샘플 값을 이용해 계산한다.

### Mapping Texture Coordinates to Texel Coordinates

#### (1/2)

##### $$(s*w,t*h) \rightarrow (S,T)$$

![Mapping_Texture_Coordinates_to_Texel_Coordinates](./Images/Mapping_Texture_Coordinates_to_Texel_Coordinates.png)

- Normalized Texture Coordinate $(s,t)$를 이미지 크기 $(w,h)$에 따라 Texel Space로 대응시킨다.
- 예: $s = 0.5$이면 이미지의 가로 방향 가운데 근처를 가리킨다.

#### (2/2)

- Fragment의 보간 UV $(s,t)$에 대해 연속 Texel coordinates $(S,T)=(w*s,h*t)$를 계산한다.
- Point sampling은 해당 표본 위치를 포함하는 하나의 Texel 값을 선택한다.

## Wrapping

### Wrapping Modes

- $s$와 $t$가 $[0,1]$을 벗어나더라도 유효한 Texture coordinates로 취급할 수 있다.
- Texture보다 넓은 다각형 표면에 무늬를 반복 적용할 때 흔히 사용한다.
- 기본 범위 밖의 값을 어떤 이미지 위치에 대응시키는지 결정하는 것이 Wrapping이다.
- 큰 다각형에 작은 Texture를 붙이려면 UV를 유효한 Texel coordinates로 바꾸는 규칙이 필요
- **Repeat**: UV의 정수 부분을 제거하고 소수 부분만 사용해 이미지를 반복
- **Clamp-to-Edge**: 범위 밖 UV를 이미지 가장자리 Texel에 대응

#### Wrapping with Repeat
![Wrapping_with_Reapeat](./Images/Wrapping_with_Reapeat.png)

- 왼쪽: 기본 범위 $[0,1] \times [0,1]$에 있는 이미지
- 오른쪽: UV범위를 $[0,2] \times [0,2]$로 넓혀 같은 이미지를 가로 두 번, 세로 두 번 반복한 결과

##### Calculate

- Texture Image를 수평과 수직 방향으로 각각 반복. 이를 타일링(Tiling)이라고도 한다.
- 반복 좌표는 원래 값의 정수 부분을 버린 소수 부분이다.
- $repeat(s) \leftarrow s - \lfloor s \rfloor$, $repeat(t) \leftarrow t - \lfloor t \rfloor$ $(\lfloor \rfloor = floor())$
- 예: $s=2.25$일 때 반복 주소는 $0.25$이다. $2.25-2=0.25$

#### Wrapping with Mirror

![Wrapping_with_Mirror](./Images/Wrapping_with_Mirror.png)

- Mirror 방식은 이미지를 반복하되 이웃한 타일을 좌우 또는 상하로 뒤집는다.

##### Calculate

$$ \begin{aligned} mirror(s) &\leftarrow \begin{cases} s - \lfloor s \rfloor & \lfloor s \rfloor \text{ is even} \\ 1.0 - (s - \lfloor s \rfloor) & \lfloor s \rfloor \text{ is odd} \end{cases} \\ mirror(t) &\leftarrow \begin{cases} t - \lfloor t \rfloor & \lfloor t \rfloor \text{ is even} \\ 1.0 - (t - \lfloor t \rfloor) & \lfloor t \rfloor \text{ is odd} \end{cases} \end{aligned} $$

- 수평과 수직 방향으로 Texture를 반복하면서 매 두 번째 구간을 반전한다.
- 구간 번호 $floor(s)$가 짝수면 소수 부분 $f=s-floor(s)$를 사용한다.
- 홀수면 $1-f$를 사용한다. $t$축에도 같은 계산을 독립적으로 적용한다.

#### Wrapping with Clamp-to-Edge

![Wrapping_with_Clamp-to-Edge](./Images/Wrapping_with_Clamp-to-Edge.png)

##### $$clamp(s) \leftarrow max(min(s,1.0),0.0) \\ clamp(t) \leftarrow max(min(t,1.0),0.0)$$

- Texture coordinates가 $[0,1]$ 밖에 있으면 가장 가까운 이미지 가장자리로 제한한다.
- 그림에서는 Texture가 반복되지 않고 가장자리의 색이 바깥 영역에 이어지는 모습을 보여준다.

## Blending

### Color Combiner or Texture Blending Modes

- Fragment에는 Texture에서 읽은 색과 조명 등으로 얻은 표면 색이 함께 있을 수 있다.
- 두 색을 조합하는 대표적 방법으로 **Decal, Modulate, Replace**가 있다.
- 각 모드는 Texture color를 표면 색과 어떤 방식으로 결합하는지 정의한다.

#### Decal

![Decal](./Images/Decal.png)

- Texture Image를 표면 위에 **Decal(스티커)** 처럼 입히는 모습을 보여준다.
- Texture의 투명도에 따라 원래 표면과 Texture가 섞일 수 있다.

##### Calculate

##### $$C = C_s + \alpha_t(C_t - C_s)$$

- Texture 알파 $\alpha_t$를 사용해 Surface color($C_s$)와 Texture color($C_t$)를 혼합한다.
- $\alpha_t=0$ $\rightarrow$ Surface color, $\alpha_t=1$ $\rightarrow$ Texture color를 사용한다.

#### Modulate

![Modulate](./Images/Modulate.png)

- Texture Image Surface의 조명·색상을 곱해 음영이 적용된 모습을 보여준다.
- 오리 Texture의 색이 표면 색 변화에 따라 달라진다.

##### Calculate

##### $$C = C_s \bigotimes C_t = (r_sr_t, g_sg_t, b_sb_t)$$

- Surface color($C_s$)와 Texture color($C_t$)의 각 RGB 성분끼리 곱한다.
- Texture의 기본 무늬는 유지하면서 Surface의 음영·색 효과를 반영할 수 있다.
> [!NOTE]
> $\bigotimes$: '벡터 내적'이 아니라 '성분별 곰셈'이다.
#### Replace

![Replace](./Images/Replace.png)

- 표면의 기존 색상과 무관하게 Texture Image color로 표시하는 모습이다.
- 오리 이미지의 색상이 다른 표면 색을 덮어쓰는 효과를 보여준다.

##### Calculate

##### $$C = C_t = (r_t,g_t,b_t)$$

- Texture color가 Surface color를 대체하거나 덮어쓴다.
- Surface color($C_s$)와 Texture color($C_t$)가 있을 때 최종 색상 $C=C_t$이다.
- RGB 성분으로 표현하면 $C = (r_t,g_t,b_t)$이다.

---

# API

> 범위: OpenGL 4.5 Core DSA 기반 2D Texture 객체 생성, 저장 공간 할당, 이미지 업로드, Sampling 설정, Mipmap, Texture Unit 및 Sampler 연결, 객체 삭제.

## 1. Texture 객체 생성

### `glCreateTextures(GLenum target, GLsizei n, GLuint *textures)`
```
// glCreateTextures(GLenum target, GLsizei n, GLuint *textures)
//   역할: Texture 객체를 생성하고 Texture의 유형을 지정한다.
//   target    = 생성할 Texture의 유형
//               GL_TEXTURE_1D       = 1차원 Texture
//               GL_TEXTURE_2D       = 2차원 Texture
//               GL_TEXTURE_3D       = 3차원 Texture
//               GL_TEXTURE_2D_ARRAY = 2차원 Texture 배열
//               GL_TEXTURE_CUBE_MAP = 큐브맵 Texture
//   n         = 생성할 Texture 객체의 개수
//   *textures = 생성된 Texture ID를 저장할 주소
//   주의: 객체만 생성하며 이미지 저장 공간은 아직 할당하지 않는다.
//   예: glCreateTextures(GL_TEXTURE_2D, 1, &texture);
```

## 2. Texture 저장 공간 할당

### `glTextureStorage2D(GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)`
```
// glTextureStorage2D(GLuint texture, GLsizei levels, GLenum internalformat, GLsizei width, GLsizei height)
//   역할: Texture 이미지와 Mipmap을 저장할 Immutable Storage를 할당한다.
//   texture        = Texture 객체 ID
//   levels         = 할당할 Mipmap Level 개수 (기본 Level 0 포함)
//   internalformat = GPU 내부 저장 형식 (Sized Internal Format)
//                    GL_R8           = R 채널 8bit
//                    GL_RG8          = RG 채널 각각 8bit
//                    GL_RGB8         = RGB 채널 각각 8bit
//                    GL_RGBA8        = RGBA 채널 각각 8bit
//                    GL_SRGB8_ALPHA8 = sRGB 색상 및 선형 Alpha
//                    GL_RGBA32F      = RGBA 채널 각각 32bit float
//   width          = Level 0의 가로 크기 (Texel 단위)
//   height         = Level 0의 세로 크기 (Texel 단위)
//   주의: 할당 후 크기, 내부 형식, Level 개수는 변경할 수 없다.
//         픽셀 데이터는 변경 가능하며 할당만으로 초기화되지 않는다.
//         Mipmap 미사용 시 levels = 1로 지정한다.
//   예: glTextureStorage2D(texture, 1, GL_RGBA8, width, height);
```

## 3. Texture 이미지 데이터 업로드

### `glTextureSubImage2D(GLuint texture, GLint level, GLint xoffset, GLint yoffset, GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels)`
```
// glTextureSubImage2D(GLuint texture, GLint level, GLint xoffset, GLint yoffset,
//                     GLsizei width, GLsizei height, GLenum format, GLenum type, const void *pixels)
//   역할: 이미 할당된 Texture 저장 공간에 이미지 데이터를 업로드한다.
//   texture = Texture 객체 ID
//   level   = 데이터를 업로드할 Mipmap Level
//   xoffset = 업로드 시작 X 위치 (Texel 단위)
//   yoffset = 업로드 시작 Y 위치 (Texel 단위)
//   width   = 업로드 영역의 가로 크기
//   height  = 업로드 영역의 세로 크기
//   format  = 입력 데이터의 채널 구성
//             GL_RED  = R
//             GL_RG   = RG
//             GL_RGB  = RGB
//             GL_RGBA = RGBA
//   type    = 입력 데이터의 성분 자료형 (일반적인 비압축 데이터 기준)
//             GL_UNSIGNED_BYTE = unsigned byte
//             GL_UNSIGNED_SHORT = unsigned short
//             GL_FLOAT = float
//   *pixels = CPU 이미지 데이터 주소 (Pixel Unpack Buffer 미사용 시)
//   주의: 먼저 저장 공간을 할당해야 하며 업로드 영역은 해당 Level 범위 이내여야 한다.
//         GL_PIXEL_UNPACK_BUFFER가 연결되어 있으면 pixels는 버퍼 내 바이트 Offset이다.
//         GL_UNPACK_ALIGNMENT 등 Pixel Unpack 상태의 영향을 받는다.
//   예: glTextureSubImage2D(texture, 0, 0, 0, width, height,
//                           GL_RGBA, GL_UNSIGNED_BYTE, pixels);
```

### `glPixelStorei(GLenum pname, GLint param)`
```
// glPixelStorei(GLenum pname, GLint param)
//   역할: 이미지 데이터 전송 시 메모리의 배치 방식을 설정한다.
//   pname = 설정할 Pixel Store 속성
//           GL_UNPACK_ALIGNMENT = 업로드 시 각 행의 시작 주소 정렬 단위
//           GL_PACK_ALIGNMENT   = 읽기 시 각 행의 시작 주소 정렬 단위
//   param = 정렬 단위 (1, 2, 4, 8 바이트 / 기본값 4)
//   주의: DSA 전용 API가 아니며 OpenGL Context의 전역 상태를 변경한다.
//         패딩 없는 RGB8 이미지의 행 크기가 4의 배수가 아니면 1로 설정한다.
//         다른 업로드에 영향을 주지 않도록 기존 상태를 복원하는 것이 좋다.
//   예: glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
```

## 4. Texture Sampling 속성 설정

### `glTextureParameteri(GLuint texture, GLenum pname, GLint param)`
```
// glTextureParameteri(GLuint texture, GLenum pname, GLint param)
//   역할: Texture의 정수형 속성 및 열거형 속성을 설정한다.
//   texture = Texture 객체 ID
//   pname   = 설정할 Texture 속성
//             GL_TEXTURE_MIN_FILTER = 축소 시 Filtering
//             GL_TEXTURE_MAG_FILTER = 확대 시 Filtering
//             GL_TEXTURE_WRAP_S     = U 방향 Wrapping
//             GL_TEXTURE_WRAP_T     = V 방향 Wrapping
//             GL_TEXTURE_WRAP_R     = 세 번째 좌표 방향 Wrapping
//   param   = pname에 적용할 값
//   주의: pname에 따라 사용할 수 있는 param이 다르다.
//         별도 Sampler Object를 연결하면 해당 객체의 Sampling 설정이 우선한다.
//   예: glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
```

#### Filtering
```
// GL_NEAREST                = 가장 가까운 Texel 사용
// GL_LINEAR                 = 인접 Texel 보간 (2D에서는 일반적으로 4개)
// GL_NEAREST_MIPMAP_NEAREST = 가까운 Mipmap에서 Nearest Sampling
// GL_LINEAR_MIPMAP_NEAREST  = 가까운 Mipmap에서 Linear Sampling
// GL_NEAREST_MIPMAP_LINEAR  = 두 Mipmap의 Nearest 결과 보간
// GL_LINEAR_MIPMAP_LINEAR   = 두 Mipmap의 Linear 결과 보간
// 주의: MAG_FILTER는 GL_NEAREST, GL_LINEAR만 허용한다.
//       Mipmap 미사용 시 MIN_FILTER도 GL_NEAREST 또는 GL_LINEAR로 설정하는 것이 명확하다.
// 예: glTextureParameteri(texture, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
//     glTextureParameteri(texture, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
```

#### Wrapping
```
// GL_REPEAT          = Texture 반복
// GL_MIRRORED_REPEAT = 반전시키며 반복
// GL_CLAMP_TO_EDGE   = 가장자리 Texel 값 유지
// GL_CLAMP_TO_BORDER = 범위 밖에서 Border Color 사용 (Filtering의 영향을 받음)
// 주의: 2D Texture는 일반적으로 S, T 방향을 설정한다.
// 예: glTextureParameteri(texture, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
//     glTextureParameteri(texture, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
```

## 5. Mipmap 생성

### `glGenerateTextureMipmap(GLuint texture)`
```
// glGenerateTextureMipmap(GLuint texture)
//   역할: 기본 Texture Level을 바탕으로 하위 해상도의 Mipmap 데이터를 생성한다.
//   texture = Texture 객체 ID
//   주의: DSA Immutable Storage에서는 필요한 Level을 미리 할당해야 한다.
//         전체 Mipmap 체인의 Level 개수 = 1 + floor(log2(max(width, height)))
//         기본 Level의 데이터를 먼저 업로드한다.
//         생성된 Mipmap을 활용하려면 적절한 MIN_FILTER를 지정한다.
//   예: glGenerateTextureMipmap(texture);
```

## 6. Texture Unit 연결

### `glBindTextureUnit(GLuint unit, GLuint texture)`
```
// glBindTextureUnit(GLuint unit, GLuint texture)
//   역할: Texture 객체를 지정한 Texture Unit에 연결한다.
//   unit    = Texture Unit의 정수 인덱스 (0, 1, 2, ...)
//   texture = Texture 객체 ID (0이면 해당 Unit의 Texture 연결 해제)
//   주의: GL_TEXTURE0이 아닌 정수 0을 전달한다.
//         Texture Unit 번호와 Texture 객체 ID는 서로 다른 값이다.
//         Texture는 VAO에 연결되는 것이 아니라 Texture Unit에 연결된다.
//   예: glBindTextureUnit(0, texture);
```

## 7. Sampler Uniform 설정

### `glGetUniformLocation(GLuint program, const GLchar *name)`
```
// glGetUniformLocation(GLuint program, const GLchar *name)
//   역할: 링크된 Shader Program에서 활성 Uniform의 Location을 조회한다.
//   program = Shader Program ID
//   *name   = Uniform 변수 이름
//   반환값  = GLint 타입의 Uniform Location (찾을 수 없으면 -1)
//   주의: Location은 Program마다 다르며 재링크 후 다시 조회해야 한다.
//   예: GLint location = glGetUniformLocation(program, "uTexture");
```

### `glProgramUniform1i(GLuint program, GLint location, GLint v0)`
```
// glProgramUniform1i(GLuint program, GLint location, GLint v0)
//   역할: 지정한 Shader Program의 정수형 Uniform 값을 설정한다.
//   program  = Shader Program ID
//   location = Uniform Location
//   v0       = 전달할 정수 값 (Sampler의 경우 Texture Unit 번호)
//   주의: Sampler에는 Texture 객체 ID가 아닌 Texture Unit 번호를 전달한다.
//         glUseProgram 없이도 설정할 수 있다.
//         location이 -1이면 설정이 무시된다.
//   예: glProgramUniform1i(program, location, 0);
```

## 8. Texture 객체 삭제

### `glDeleteTextures(GLsizei n, const GLuint *textures)`
```
// glDeleteTextures(GLsizei n, const GLuint *textures)
//   역할: Texture 객체를 삭제한다.
//   n         = 삭제할 Texture 객체 개수
//   *textures = 삭제할 Texture ID 배열의 주소
//   주의: Legacy와 DSA에서 동일한 API를 사용한다.
//         C++ 변수에 저장된 ID가 자동으로 0이 되지는 않는다.
//   예: glDeleteTextures(1, &texture);
//       texture = 0;
```

## 참고 문서

- [Khronos OpenGL Reference Pages](https://registry.khronos.org/OpenGL-Refpages/gl4/)
- [Texture - OpenGL Wiki](https://wikis.khronos.org/opengl/Texture)

# Texture GLSL

> 범위: GLSL 4.50 기반 2D Texture Coordinate 전달, Sampler 선언 및 Binding, Texture Sampling 내장 함수.

## 1. Texture Coordinate 전달

### `layout(location = 2) in vec2 aTexCoord;`
```
// layout(location = 2) in vec2 aTexCoord;
//   역할: Vertex Shader에서 VAO의 Attribute 2번에 대응하는 UV 데이터를 입력받는다.
//   location = Vertex Attribute 인덱스 (2는 예시)
//   in       = Shader 입력 한정자
//   vec2     = U, V 두 실수 성분을 가지는 벡터
//   aTexCoord = Texture Coordinate 변수 이름
//   주의: 실제 VAO에 설정한 Attribute 번호 및 데이터 형식과 일치해야 한다.
```

### `out vec2 vTexCoord;` / `in vec2 vTexCoord;`
```
// out vec2 vTexCoord; (Vertex Shader)
//   역할: UV 좌표를 다음 Shader Stage로 전달한다.
//   예: vTexCoord = aTexCoord;
//
// in vec2 vTexCoord; (Fragment Shader)
//   역할: Rasterization 과정에서 보간된 UV 좌표를 입력받는다.
//   주의: 기본 smooth 보간은 Perspective-Correct 방식이다.
//         일반적인 VS/FS 연결에서는 변수 이름과 타입을 일치시킨다.
```

## 2. Sampler 선언 및 Texture Unit 연결

### `uniform sampler2D uTexture;`
```
// uniform sampler2D uTexture;
//   역할: 2D Texture를 참조하고 샘플링할 수 있는 Sampler Uniform을 선언한다.
//   uniform   = Shader에서 읽기 전용인 Uniform 입력 한정자
//   sampler2D = 부동소수점 또는 정규화 형식의 2D Texture용 Sampler 자료형
//   uTexture  = Sampler 변수 이름
//   주의: 이미지 데이터 자체나 Texture ID를 저장하는 변수가 아니다.
//         참조할 Texture Unit 번호를 지정한다.
//         정수형 Texture는 isampler2D 또는 usampler2D를 사용한다.
//   예: vec4 color = texture(uTexture, vTexCoord);
```

### 주요 Sampler 자료형
```
// sampler1D       = GL_TEXTURE_1D
// sampler2D       = GL_TEXTURE_2D
// sampler3D       = GL_TEXTURE_3D
// samplerCube     = GL_TEXTURE_CUBE_MAP
// sampler2DArray  = GL_TEXTURE_2D_ARRAY
// sampler2DMS     = GL_TEXTURE_2D_MULTISAMPLE
// sampler2DShadow = Depth 비교 Sampling을 사용하는 GL_TEXTURE_2D
// isampler2D      = 부호 있는 정수형 2D Texture
// usampler2D      = 부호 없는 정수형 2D Texture
// 주의: Texture Target과 내부 형식에 적합한 Sampler를 사용해야 한다.
```

### `layout(binding = 0) uniform sampler2D uTexture;`
```
// layout(binding = 0) uniform sampler2D uTexture;
//   역할: Sampler가 참조할 초기 Texture Unit 번호를 GLSL에서 직접 지정한다.
//   binding = Texture Unit 인덱스
//   주의: Texture 객체 자체를 연결하지는 않는다.
//         C++에서 glBindTextureUnit(0, texture)를 수행해야 한다.
//         이후 glProgramUniform1i 등으로 Sampler 값을 변경할 수 있다.
//         layout(location)의 Attribute 번호와는 별개의 번호 체계이다.
```

## 3. Texture Sampling 내장 함수

> 아래 함수 원형은 GLSL 4.50의 일반적인 `sampler2D` 오버로드를 기준으로 한다. 다른 Sampler 자료형의 오버로드 및 일부 선택적 인자는 생략한다.

### `vec4 texture(sampler2D sampler, vec2 P)`
```
// vec4 texture(sampler2D sampler, vec2 P)
//   역할: UV 좌표를 이용하여 Texture를 샘플링한다.
//   sampler = 참조할 Sampler
//   P       = 정규화된 UV 좌표
//   반환값  = vec4 타입의 Sampling 결과 (RGBA)
//   주의: Filtering, Wrapping, Mipmap 설정이 적용된다.
//         Fragment Shader에서는 일반적으로 좌표 미분을 통해 LOD를 계산한다.
//         다른 Shader Stage에서는 암시적 미분을 사용할 수 없다.
//         GL_RGB8의 Alpha는 기본 Swizzle 설정에서 1.0이다.
//   예: vec4 color = texture(uTexture, vTexCoord);
```

### `ivec2 textureSize(sampler2D sampler, int lod)`
```
// ivec2 textureSize(sampler2D sampler, int lod)
//   역할: 지정한 Mipmap Level의 Texture 해상도를 반환한다.
//   sampler = 참조할 Sampler
//   lod     = 조회할 Mipmap Level (기본 Level 기준)
//   반환값  = ivec2(width, height)
//   주의: 접근 가능한 유효 Level을 지정한다.
//   예: ivec2 size = textureSize(uTexture, 0);
//       vec2 texelSize = 1.0 / vec2(size);
```

### `vec4 texelFetch(sampler2D sampler, ivec2 P, int lod)`
```
// vec4 texelFetch(sampler2D sampler, ivec2 P, int lod)
//   역할: 정수형 Texel 좌표를 이용하여 특정 Texel을 직접 읽는다.
//   sampler = 참조할 Sampler
//   P       = 정수형 Texel 인덱스 (x, y)
//   lod     = 참조할 Mipmap Level
//   반환값  = vec4 타입의 Texel 값
//   주의: 일반적인 Filtering 및 Wrapping을 적용하지 않는다.
//         유효한 Texel 좌표 및 Level을 사용해야 한다.
//   예: vec4 color = texelFetch(uTexture, ivec2(2, 1), 0);
```

### `vec4 textureLod(sampler2D sampler, vec2 P, float lod)`
```
// vec4 textureLod(sampler2D sampler, vec2 P, float lod)
//   역할: 명시적으로 지정한 LOD를 이용하여 Texture를 샘플링한다.
//   sampler = 참조할 Sampler
//   P       = 정규화된 UV 좌표
//   lod     = Sampling에 사용할 LOD (실수형)
//   반환값  = vec4 타입의 Sampling 결과
//   주의: 실제 Level 선택 및 보간은 Filtering과 LOD 제한 설정의 영향을 받는다.
//   예: vec4 color = textureLod(uTexture, vTexCoord, 2.0);
```

### `vec4 textureOffset(sampler2D sampler, vec2 P, ivec2 offset)`
```
// vec4 textureOffset(sampler2D sampler, vec2 P, ivec2 offset)
//   역할: UV 좌표에 정수형 Texel Offset을 적용하여 샘플링한다.
//   sampler = 참조할 Sampler
//   P       = 정규화된 UV 좌표
//   offset  = Texel 단위의 정수형 이동량
//   반환값  = vec4 타입의 Sampling 결과
//   주의: offset은 컴파일 타임 상수 표현식이어야 한다.
//         구현체가 지원하는 Offset 범위를 벗어나지 않아야 한다.
//   예: vec4 right = textureOffset(uTexture, vTexCoord, ivec2(1, 0));
```

### `vec4 textureGrad(sampler2D sampler, vec2 P, vec2 dPdx, vec2 dPdy)`
```
// vec4 textureGrad(sampler2D sampler, vec2 P, vec2 dPdx, vec2 dPdy)
//   역할: UV 좌표의 명시적 미분값을 이용하여 Texture를 샘플링한다.
//   sampler = 참조할 Sampler
//   P       = 정규화된 UV 좌표
//   dPdx    = 화면 X 방향에 대한 UV 변화율
//   dPdy    = 화면 Y 방향에 대한 UV 변화율
//   반환값  = vec4 타입의 Sampling 결과
//   주의: dFdx, dFdy를 이용하는 아래 예제는 Fragment Shader 기준이다.
//         미분은 비균일 제어 흐름에서 정의되지 않을 수 있다.
//   예: vec4 color = textureGrad(uTexture, vTexCoord,
//                                 dFdx(vTexCoord), dFdy(vTexCoord));
```

### `vec4 textureGather(sampler2D sampler, vec2 P, int comp)`
```
// vec4 textureGather(sampler2D sampler, vec2 P, int comp)
//   역할: Bilinear Sampling에 대응하는 주변 4개 Texel에서 특정 성분을 수집한다.
//   sampler = 참조할 Sampler
//   P       = 정규화된 UV 좌표
//   comp    = 수집할 성분 인덱스 (0 = R, 1 = G, 2 = B, 3 = A / 생략 시 0)
//   반환값  = 각 Texel에서 수집한 성분 4개
//   주의: comp는 컴파일 타임 상수 표현식이어야 한다.
//         반환값은 단일 Texel의 RGBA 색상이 아니다.
//         기본 Texture Level에서 값을 수집하며 일반적인 Mipmap 선택과 다르다.
//   예: vec4 redValues = textureGather(uTexture, vTexCoord, 0);
```

### `int textureQueryLevels(sampler2D sampler)`
```
// int textureQueryLevels(sampler2D sampler)
//   역할: Texture에서 접근 가능한 Mipmap Level 개수를 조회한다.
//   sampler = 참조할 Sampler
//   반환값  = 접근 가능한 Level 개수
//   주의: 최대 Level 인덱스가 아니라 개수를 반환한다.
//         불완전한 Texture 또는 연결되지 않은 Texture에서는 0을 반환한다.
//   예: int levels = textureQueryLevels(uTexture);
```

### `vec2 textureQueryLod(sampler2D sampler, vec2 P)`
```
// vec2 textureQueryLod(sampler2D sampler, vec2 P)
//   역할: 해당 좌표에서 일반적인 Texture Sampling에 사용될 LOD 정보를 조회한다.
//   sampler = 참조할 Sampler
//   P       = 정규화된 UV 좌표
//   반환값  = vec2 타입의 LOD 정보
//             x = 접근할 Mipmap 배열에 관한 Level 정보
//             y = LOD 계산 결과 (Level 제한 적용 전)
//   주의: GLSL 4.50 Core에서는 Fragment Shader에서 사용한다.
//         실제 색상을 샘플링하는 함수는 아니다.
//   예: vec2 lodInfo = textureQueryLod(uTexture, vTexCoord);
```

## 4. Texture 처리 관련 GLSL 키워드

### `discard;`
```
// discard;
//   역할: Fragment Shader에서 현재 Fragment를 폐기한다.
//   주의: Alpha Cutout 등에 사용하며 Alpha Blending과는 다르다.
//         RGB Texture는 기본 Alpha가 1.0이므로 아래 조건에 해당하지 않는다.
//   예: vec4 color = texture(uTexture, vTexCoord);
//       if (color.a < 0.1) discard;
```

## 참고 문서

- [Sampler (GLSL) - OpenGL Wiki](https://wikis.khronos.org/opengl/Sampler_(GLSL))
- [GLSL 4.50 Specification](https://registry.khronos.org/OpenGL/specs/gl/GLSLangSpec.4.50.pdf)
