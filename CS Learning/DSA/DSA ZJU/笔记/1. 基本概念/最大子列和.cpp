#include <bits/stdc++.h>
#ifdef _WIN32
#include <windows.h>
#include <process.h>
#else
#include <sys/wait.h>
#include <unistd.h>
#endif

using namespace std;

int MaxSubseqSum1(int A[],int N){
    int ThisSum,MaxSum=0;     
    for (int i=0;i<N;i++){
        for (int j=i;j<N;j++){
            ThisSum=0;
            for (int k=i;k<=j;k++) ThisSum+=A[k];
            if (ThisSum>MaxSum) MaxSum=ThisSum;
        }
    }
    return MaxSum;
}

int MaxSubseqSum2(int A[],int N){
    int ThisSum,MaxSum=0;
    for (int i=0;i<N;i++){
        ThisSum=0;
        for (int j=i;j<N;j++){
            ThisSum+=A[j];
            if (ThisSum>MaxSum) MaxSum=ThisSum;
        }
    }
    return MaxSum;
}

int Max3( int A, int B, int C ){
    /* 返回3个整数中的最大值 */
    return A > B ? A > C ? A : C : B > C ? B : C;
}

int DivideAndConquer( int List[], int left, int right ){ 
    /* 分治法求List[left]到List[right]的最大子列和 */
    int MaxLeftSum, MaxRightSum; /* 存放左右子问题的解 */
    int MaxLeftBorderSum, MaxRightBorderSum; /*存放跨分界线的结果*/

    int LeftBorderSum, RightBorderSum;
    int center, i;

    if( left == right )  { /* 递归的终止条件，子列只有1个数字 */
        if( List[left] > 0 )  return List[left];
        else return 0;
    }

    /* 下面是"分"的过程 */
    center = ( left + right ) / 2; /* 找到中分点 */
    /* 递归求得两边子列的最大和 */
    MaxLeftSum = DivideAndConquer( List, left, center );
    MaxRightSum = DivideAndConquer( List, center+1, right );

    /* 下面求跨分界线的最大子列和 */
    MaxLeftBorderSum = 0; LeftBorderSum = 0;
    for( i=center; i>=left; i-- ) { /* 从中线向左扫描 */
        LeftBorderSum += List[i];
        if( LeftBorderSum > MaxLeftBorderSum )
            MaxLeftBorderSum = LeftBorderSum;
    } /* 左边扫描结束 */

    MaxRightBorderSum = 0; RightBorderSum = 0;
    for( i=center+1; i<=right; i++ ) { /* 从中线向右扫描 */
        RightBorderSum += List[i];
        if( RightBorderSum > MaxRightBorderSum )
            MaxRightBorderSum = RightBorderSum;
    } /* 右边扫描结束 */

    /* 下面返回"治"的结果 */
    return Max3( MaxLeftSum, MaxRightSum, MaxLeftBorderSum + MaxRightBorderSum );
}

int MaxSubseqSum3( int List[], int N ){ 
    /* 保持与前2种算法相同的函数接口 */
    return DivideAndConquer( List, 0, N-1 );
}

int MaxSubseqSum4(int A[],int N){
    int ThisSum,MaxSum;
    ThisSum=MaxSum=0;
    for (int i=0;i<N;i++){
        ThisSum+=A[i];
        if (ThisSum>MaxSum) MaxSum=ThisSum;
        else if (ThisSum<0) ThisSum=0;
    }
    return MaxSum;
}

constexpr int TIME_LIMIT_SECONDS = 3;
using Algorithm = int (*)(int[], int);
const Algorithm algorithms[] = {MaxSubseqSum1, MaxSubseqSum2, MaxSubseqSum3, MaxSubseqSum4};
constexpr int ALGORITHM_COUNT = sizeof(algorithms) / sizeof(algorithms[0]);

#ifdef _WIN32
void CALLBACK onTimeout(PVOID, BOOLEAN){
    ExitProcess(EXIT_FAILURE);
}
#endif

// 只在子进程中运行，超时不会影响其余算法。
int benchmark(int index, int N, unsigned seed){
    // 相同的种子生成相同的数组，生成时间不计入算法耗时。
    mt19937 rng(seed);
    uniform_int_distribution<int> value(-100, 100);
    vector<int> A(N);
    for (int &x : A) x = value(rng);

#ifdef _WIN32
    HANDLE timer;
    if (!CreateTimerQueueTimer(&timer, nullptr, onTimeout, nullptr,
                               TIME_LIMIT_SECONDS * 1000, 0, WT_EXECUTEONLYONCE))
        return EXIT_FAILURE;
#else
    alarm(TIME_LIMIT_SECONDS);
#endif

    const auto start = chrono::steady_clock::now();
    volatile int result = algorithms[index](A.data(), N); // 保留计算结果，避免调用被优化掉
    const auto elapsed = chrono::steady_clock::now() - start;
    (void)result;

#ifdef _WIN32
    DeleteTimerQueueTimer(nullptr, timer, INVALID_HANDLE_VALUE);
#else
    alarm(0);
#endif
    if (elapsed >= chrono::seconds(TIME_LIMIT_SECONDS)) return EXIT_FAILURE;
    cout << fixed << setprecision(6) << chrono::duration<double, milli>(elapsed).count()
         << " ms" << endl;
    return EXIT_SUCCESS;
}

int main(int argc, char* argv[]){
#ifdef _WIN32
    // Windows 子进程通过命令行接收算法编号、数组长度和随机种子。
    if (argc == 5 && string(argv[1]) == "--run"){
        int index = stoi(argv[2]), N = stoi(argv[3]);
        if (index < 0 || index >= ALGORITHM_COUNT || N <= 0) return EXIT_FAILURE;
        return benchmark(index, N, stoul(argv[4]));
    }
    wchar_t program[32768];
    DWORD length = GetModuleFileNameW(nullptr, program, 32768);
    if (length == 0 || length >= 32768) return EXIT_FAILURE;
#endif

    int N;
    cout << "请输入数组长度 N" << endl;
    if (!(cin >> N) || N <= 0){
        cerr << "N 必须是正整数" << endl;
        return EXIT_FAILURE;
    }

    const unsigned seed = random_device{}();
    for (int i = 0; i < ALGORITHM_COUNT; ++i){
        cout << "MaxSubseqSum" << i + 1 << "  " << flush;
#ifdef _WIN32
        wstring id = to_wstring(i), sizeArg = to_wstring(N), seedArg = to_wstring(seed);
        const wchar_t* args[] = {L"benchmark", L"--run", id.c_str(), sizeArg.c_str(), seedArg.c_str(), nullptr};
        bool ok = _wspawnv(_P_WAIT, program, args) == EXIT_SUCCESS;
#else
        pid_t pid = fork();
        if (pid == 0) _exit(benchmark(i, N, seed));
        int status;
        bool ok = pid > 0 && waitpid(pid, &status, 0) == pid &&
                  WIFEXITED(status) && WEXITSTATUS(status) == EXIT_SUCCESS;
#endif
        if (!ok) cout << "NA" << endl;
    }
    return 0;
}