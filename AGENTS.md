# Agent Instructions

## 변경기반 테스트 (Change-Based Testing) Workflow

사용자가 "코드가 변경됬어. 변경기반 테스트 수행해줘" 라고 요청하면:

### ❌ 하지 말아야 할 것
- .tst 파일을 절대 수정하지 않는다
- 테스트 케이스 값을 변경하지 않는다
- 테스트 기대값을 코드에 맞추지 않는다

### ✅ 수행할 것 (rebuild + execute 만)
1. 변경된 소스 코드 확인 (`source/**/*.c`, `source/**/*.h`)
2. RE_Build 모든 환경 (`manage --project <workspace_dir>/<PROJECT>.vcm --build`)
3. 기존 테스트 삭제 (`manage --project <workspace_dir>/<PROJECT>.vcm -c <COMPILER> -t <TESTSUITE> -e <ENV> --clicast-args "test delete all"`)
4. .tst 파일 reload (`manage --project <workspace_dir>/<PROJECT>.vcm -c <COMPILER> -t <TESTSUITE> -e <ENV> --clicast-args "test script run <path.tst>"`)
5. Execute all (`manage --project <workspace_dir>/<PROJECT>.vcm -c <COMPILER> -t <TESTSUITE> -e <ENV> --clicast-args "execute all"`)
6. PASS/FAIL 결과를 사용자에게 보고
7. 실패가 있을 경우 **"이 변경이 의도된 것인가요?"** 라고 사용자에게 먼저 질문
8. 사용자가 테스트 업데이트를 요청할 때만 .tst 파일 수정

## 환경 탐색 방법
- VCM 프로젝트: `ls <workspace_dir>/*.vcm`
- 환경 목록 조회: `manage --project <workspace_dir>/<PROJECT>.vcm --list`
- 자세한 환경 목록: `manage --project <workspace_dir>/<PROJECT>.vcm -c <COMPILER> -t <TESTSUITE> --list`
- `.env` 파일 목록으로 환경 식별: `ls <workspace_dir>/*.env`
- 각 `.env` 파일명에서 확장자 제거 = 환경 이름

## 리포트 생성 규칙
- 모든 리포트는 **HTML 형식**으로 생성
- 리포트 생성 전 `VCAST_CUSTOM_REPORT_FORMAT`을 `HTML`로 설정
- 리포트 저장 경로: `reports/` 디렉토리

## 환경 생성 규칙

`.c` 파일들에 대해 단위/통합 환경을 생성할 때는 다음 규칙을 따른다:

### 환경 구성 원칙
- **단위 환경**: 각 `.c` 파일별로 1개씩 생성 (1 UUT)
- **통합 환경**: 모든 `.c` 파일을 포함하는 1개 환경 생성 (multi-UUT)
- 단위 환경은 **STATEMENT+BRANCH**, 통합 환경은 **FUNCTION+FUNCTION_CALL** 커버리지 사용
- 모든 환경은 **Whitebox YES**로 설정

### .env 파일 생성 템플릿 (단위 환경)
```
ENVIRO.NEW
ENVIRO.NAME:UNIT_<unit_name>
ENVIRO.UUT:<unit_name>
ENVIRO.WHITE_BOX:YES
ENVIRO.COVERAGE_TYPE:STATEMENT+BRANCH
ENVIRO.STUB:ALL_BY_PROTOTYPE
ENVIRO.COMPILER:GNU_C_X
ENVIRO.SEARCH_LIST:<source_dir>
ENVIRO.SEARCH_LIST:<include_dir>
ENVIRO.TYPE_HANDLED_DIRS_ALLOWED:
ENVIRO.END
```

### .env 파일 생성 템플릿 (통합 환경)
```
ENVIRO.NEW
ENVIRO.NAME:<integration_env_name>
ENVIRO.UUT:<unit_1>
ENVIRO.UUT:<unit_2>
...
ENVIRO.WHITE_BOX:YES
ENVIRO.COVERAGE_TYPE:FUNCTION+FUNCTION_CALL
ENVIRO.STUB:ALL_BY_PROTOTYPE
ENVIRO.COMPILER:GNU_C_X
ENVIRO.SEARCH_LIST:<source_dir>
ENVIRO.SEARCH_LIST:<include_dir>
ENVIRO.TYPE_HANDLED_DIRS_ALLOWED:
ENVIRO.END
```

### UUT 이름 규칙
- `ENVIRO.UUT` 값은 파일명에서 **확장자(.c) 제외**한 이름만 사용 (예: `engine_ctrl.c` → `engine_ctrl`)
- `ENVIRO.SEARCH_LIST`에 소스 디렉토리 경로가 등록되어 있어야 VectorCAST가 파일을 찾을 수 있음

### 의존성 처리
- `ENVIRO.STUB:ALL_BY_PROTOTYPE` 설정으로 UUT가 아닌 모든 의존 함수는 자동으로 prototype stub 처리됨
- 단위 환경: 의존 함수들은 stub되어 격리된 단위 테스트 가능
- 통합 환경: stub 없이 실제 함수 간 호출 관계 유지하여 통합 테스트 가능

## manage 실행 설정
- 실행파일: `/home/skim/vcast_mcp/manage`
- 작업 디렉토리: `<workspace_dir>` 
- 프로젝트: `<project_path>.vcm`
- 컴파일러: `<compiler_name>`
- clicast 명령은 `--clicast-args`를 통해 manage로 실행
- clicast 작업 디렉토리는 VCM이 관리하는 빌드 디렉토리(hash)이므로 manage를 통해 실행해야 함
- clicast 직접 실행 시 작업 디렉토리는 `CCAST_.CFG`가 있는 프로젝트 루트
