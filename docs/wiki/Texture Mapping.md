# Texture Mapping: Wiki & OpenGL API

> **범위**: Texture Mapping, Texture & Texel, Texture Space, Texel Space, Texture Coordinates(UV), UV Interpolation, Texture-to-Texel Mapping, Texture Sampling, Texture Wrapping, Texture Blending
> **관련 예제**: 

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

![[Image_Mapping.png]]

- Texture Mapping은 **Texture**라는 이미지를 더 단순한 표면에 대응시키는 작업이다.
- 그림에서는 오리 이미지(Texture)와 다각형(Polygonal Surface)을 결합한다.
- 텍스처가 다각형 모양에 맞게 적용된 표면(Texture Mapped Surface)이 나온다.

>[!note] 텍스처가 어떤 위치에 놓일지는 각 정점에 지정한 UV(텍스처 좌표)가 결정한다.

## Texture Images and Texels

- Texture Image는 여러 개의 이산적인 색상 표본으로 이루어진다.
- 각 색상 표본을Texel(**Tex**ture **El**ement)이라고 한다.
- 2의 거듭제곱 크기 이미지가 성능에 유리할 수 있다.
- 1D Texture는 선형 표면, 2D Texture는 삼각형 같은 평면 표면, 3D Texture는 체적 데이터

### Texel

![[Texel.png]]

- Texture Image에는 Texel의 위치를 식별하기 위한 별도 이산 좌표계(Texel Space)가 있다.
- 정수 좌표 쌍 $(S,T)$를 사용하고 왼쪽 아래를 원점으로 표시
- 그림의 이미지 너비와 높이는 $w$, $h$이며 특정 Texel은 예시로 $(27,12)$에 표시된다.
- 이미지 메모리를 C/C++에서 다루는 방식은 좌표 원점 또는 행 순서가 다를 수 있다.

>[!note] 그래픽스용 Texture 좌표와 이미지 파일의 행 배열 방향을 혼동하면 이미지가 위아래로 뒤집힐 수 있다.

- Texture는 폭과 높이 뿐 아니라 각 Texel에 저장하는 데이터 형식도 지정해야 한다.
- 예: 16비트 or 24비트 RGB, 32비트 RGBA, 색 인덱스 기반 형식 등

### Texture Coordinates

![[Texel_Coordinates.png]]

- Texture Coordinates는 다각형의 각 정점에 지정
- 어느 이미지의 어느 위치가 다각형 표면의 어느 정점에 대응하는지 결정
- 따라서 Texture가 표면에서 표시되는 위치와 방향을 제어

>[!note] 정점 위치가 같더라도 UV를 바꾸면 표면에 이미지가 늘어나거나 회전해 보일 수 있다.

### Texture Space

#### (1/2)

![[Texture_Space.png]]

- Texture Coordinates는 **Normalized** Texture Space에서 지정한다.
- $s$는 왼쪽에서 오른쪽으로 증가하는 수평 축, $t$는 아래에서 위로 증가하는 수직 축이다.
- 기본 정규화 영역은 $(s,t) \in [0,1] \times [0,1]$이고 왼쪽 아래는 $(0,0)$, 오른쪽 위는 $(1,1)$이다.

### (2/2)

- 정수 Texel Coordinates와 달리 Texture Space는 0부터 1까지의 연속 좌표로 나타낸다.
- Texture Space는 이미지의 폭·높이가 달라져도 정점의 UV가 다시 계산할 필요가 없다.
- 같은 모델에 다른 해상도의 Texture Image를 사용하기 편리하다.

## Understanding Texture Coordinates

### (1/2)

![[Understanding_Texture_Coordinates_1.png]]

- 왼쪽: Texture Space에 있는 원본 이미지, 오른쪽: 이미지 전체를 붙일 다각형 표면
- 네 꼭짓점에 $(0,0), (1,0), (0,1), (1,1)$같은 Texture Coordinates를 지정한다.

>[!note] 두 삼각형으로 사각형을 그리더라도 서로 맞닿는 꼭짓점에 적절한 UV를 부여하면 하나의 이미지처럼 나타난다.

### (2/2)

![[Understanding_Texture_Coordinates_2.png]]

- 이미지는 다각형의 형태에 맞게 늘어나거나 압축된다.
- Rasterizer는 각 Vertex의 UV를 보간하여 다각형 내부의 지점에 사용할 Texture Coordinates를 계산한다.
- 강의의 오리 그림은 표면의 가로·세로 비율이 달라지면 형태도 달라 보이는 사례이다.
- Rasterizer는 각 Vertex에 지정된 UV를 내부 지점까지 보간한다.
- 이렇게 구한 Fragment UV를 Texel Coordinates로 대응시키고 이미지에서 색상을 가져온다.
- 최종 색상은 Fragment Shader에서 이 샘플 값을 이용해 계산한다.

### Mapping Texture Coordinates to Texel Coordinates

#### (1/2)

##### $$(s*w,t*h) \rightarrow (S,T)$$

![[Mapping_Texture_Coordinates_to_Texel_Coordinates.png]]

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
![[Wrapping_with_Reapeat.png]]

- 왼쪽: 기본 범위 $[0,1] \times [0,1]$에 있는 이미지
- 오른쪽: UV범위를 $[0,2] \times [0,2]$로 넓혀 같은 이미지를 가로 두 번, 세로 두 번 반복한 결과

##### Calculate

- Texture Image를 수평과 수직 방향으로 각각 반복. 이를 타일링(Tiling)이라고도 한다.
- 반복 좌표는 원래 값의 정수 부분을 버린 소수 부분이다.
- $repeat(s) \leftarrow s - \lfloor s \rfloor$, $repeat(t) \leftarrow t - \lfloor t \rfloor$ $(\lfloor \rfloor = floor())$
- 예: $s=2.25$일 때 반복 주소는 $0.25$이다. $2.25-2=0.25$

#### Wrapping with Mirror

![[Wrapping_with_Mirror.png]]

- Mirror 방식은 이미지를 반복하되 이웃한 타일을 좌우 또는 상하로 뒤집는다.

##### Calculate

$$ \begin{aligned} mirror(s) &\leftarrow \begin{cases} s - \lfloor s \rfloor & \lfloor s \rfloor \text{ is even} \\ 1.0 - (s - \lfloor s \rfloor) & \lfloor s \rfloor \text{ is odd} \end{cases} \\ mirror(t) &\leftarrow \begin{cases} t - \lfloor t \rfloor & \lfloor t \rfloor \text{ is even} \\ 1.0 - (t - \lfloor t \rfloor) & \lfloor t \rfloor \text{ is odd} \end{cases} \end{aligned} $$

- 수평과 수직 방향으로 Texture를 반복하면서 매 두 번째 구간을 반전한다.
- 구간 번호 $floor(s)$가 짝수면 소수 부분 $f=s-floor(s)$를 사용한다.
- 홀수면 $1-f$를 사용한다. $t$축에도 같은 계산을 독립적으로 적용한다.

#### Wrapping with Clamp-to-Edge

![[Wrapping_with_Clamp-to-Edge.png]]

##### $$clamp(s) \leftarrow max(min(s,1.0),0.0) \\ clamp(t) \leftarrow max(min(t,1.0),0.0)$$

- Texture coordinates가 $[0,1]$ 밖에 있으면 가장 가까운 이미지 가장자리로 제한한다.
- 그림에서는 Texture가 반복되지 않고 가장자리의 색이 바깥 영역에 이어지는 모습을 보여준다.

## Blending

### Color Combiner or Texture Blending Modes

- Fragment에는 Texture에서 읽은 색과 조명 등으로 얻은 표면 색이 함께 있을 수 있다.
- 두 색을 조합하는 대표적 방법으로 **Decal, Modulate, Replace**가 있다.
- 각 모드는 Texture color를 표면 색과 어떤 방식으로 결합하는지 정의한다.

#### Decal

![[Decal.png]]

- Texture Image를 표면 위에 **Decal(스티커)** 처럼 입히는 모습을 보여준다.
- Texture의 투명도에 따라 원래 표면과 Texture가 섞일 수 있다.

##### Calculate

##### $$C = C_s + \alpha_t(C_t - C_s)$$

- Texture 알파 $\alpha_t$를 사용해 Surface color($C_s$)와 Texture color($C_t$)를 혼합한다.
- $\alpha_t=0$ $\rightarrow$ Surface color, $\alpha_t=1$ $\rightarrow$ Texture color를 사용한다.

#### Modulate

![[Modulate.png]]

- Texture Image Surface의 조명·색상을 곱해 음영이 적용된 모습을 보여준다.
- 오리 Texture의 색이 표면 색 변화에 따라 달라진다.

##### Calculate

##### $$C = C_s \bigotimes C_t = (r_sr_t, g_sg_t, b_sb_t)$$

- Surface color($C_s$)와 Texture color($C_t$)의 각 RGB 성분끼리 곱한다.
- Texture의 기본 무늬는 유지하면서 Surface의 음영·색 효과를 반영할 수 있다.
>[!note] $\bigotimes$: '벡터 내적'이 아니라 '성분별 곰셈'이다.
#### Replace

![[Replace.png]]

- 표면의 기존 색상과 무관하게 Texture Image color로 표시하는 모습이다.
- 오리 이미지의 색상이 다른 표면 색을 덮어쓰는 효과를 보여준다.

##### Calculate

##### $$C = C_t = (r_t,g_t,b_t)$$

- Texture color가 Surface color를 대체하거나 덮어쓴다.
- Surface color($C_s$)와 Texture color($C_t$)가 있을 때 최종 색상 $C=C_t$이다.
- RGB 성분으로 표현하면 $C = (r_t,g_t,b_t)$이다.

---

# API

- 