# [C++ 3D 게임 엔진 만들기 Part 1: Direct3D 11로 구현하는 렌더링 엔진](https://www.inflearn.com/course/building-a-c-3d-game)

<img width="960" height="600" alt="image" src="https://github.com/user-attachments/assets/f9d6a528-ac62-45c3-be39-ef342a92d015" />
Sponza 모델: © 2010 Frank Meinl, Crytek (McGuire Computer Graphics Archive, CC BY 3.0)

## 목표
- 메시와 텍스처가 GPU로 전달되는 과정 이해
- FBX·OBJ 파일을 엔진 전용 포맷으로 변환하는 이유에 대한 이해
- 노멀 맵이 평평한 면에 요철을 만들어 내는 방법에 대한 이해
- 그림자가 떠 보이거나 얼룩이 생기는 현상에 대한 이해
- 삼각형 수가 아닌 Draw Call이 병목이 되는 경우에 대한 이해
- 멀리 있는 텍스처가 지글거리는 이유에 대한 이해

## 내용

### 1. Win32와 Direct3D 11 기초
- Win32 창 생성과 메시지 처리
- Device, Swap Chain, Render Target, Viewport
- 정점·인덱스 버퍼, HLSL 셰이더, 첫 Draw Call

### 2. 수학 라이브러리와 카메라 변환
- Vector2·Vector3·Matrix4, 내적과 외적
- World·View·Projection 변환과 Camera Component
- Depth Buffer로 물체의 앞뒤 관계 처리

### 3. 엔진 프레임워크
- 게임 루프와 Engine·Level·Actor·Component 구조
- 엔진(DLL)과 게임 프로젝트 분리
- Transform, StaticMesh, RenderCommand 기반 렌더링
- 키보드·마우스 입력과 카메라 이동

### 4. 텍스처·머티리얼과 에셋 파이프라인
- 텍스처 매핑, Material, GPU 리소스 공유
- Assimp 기반 에셋 임포터와 전용 포맷(.cmesh / .ctexture)
- SubMesh와 멀티 머티리얼 렌더링

### 5. 조명과 그림자
- 방향광, Lambert Diffuse, Blinn-Phong Specular
- Tangent Space와 노멀 매핑
- 섀도우 매핑, PCF Soft Shadow, Shadow Bias

### 6. 실전 장면 Sponza와 마무리
- Draw Call 약 786회 → 50회: 같은 머티리얼의 SubMesh 병합 (393개 → 25개)
- 대형 장면에 맞는 그림자 범위 설정
- 알파 테스트, Mipmap, Anisotropic 필터링으로 화면 품질 개선
- 셰이더·머티리얼 코드 정리, PCH, 종료 시 리소스 해제 디버깅

## 루프
<img width="960" height="843" alt="image" src="https://github.com/user-attachments/assets/8fc2c682-ef7c-4efc-bf6a-01cebc8e0c5a" />

## 키워드
- C++
- 객체지향 프로그래밍
- 게임 엔진
- 3D 렌더링
- 컴퓨터 그래픽스
- Direct3D 11
- HLSL
- Assimp
- 그림자/노멀 매핑
