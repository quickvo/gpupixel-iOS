

#import <Foundation/Foundation.h>
#import <CoreVideo/CoreVideo.h>

@protocol RTCBeautyFilterDelegate <NSObject>

/// 远端/主输出：BASE 上按原始关键点绘制贴纸（未镜像，可读），NV12。
- (void)didReceivePixelBuffer:(CVPixelBufferRef)pixelBuffer
                        width:(int)width
                       height:(int)height;

@optional
/// 本端自视图输出：镜像 BASE 上按镜像关键点绘制贴纸（自拍朝向 + 贴纸可读），NV12。
/// 仅当 setStickerDualPresent:YES 时才会回调；否则本端应复用主输出。
- (void)didReceiveLocalPixelBuffer:(CVPixelBufferRef)pixelBuffer
                             width:(int)width
                            height:(int)height;

@end

@interface RTCBeautyFilter : NSObject

@property (nonatomic, weak) id<RTCBeautyFilterDelegate> delegate;
@property (nonatomic, assign) BOOL logEnabled;
@property (nonatomic, assign) CGFloat beautyValue;
@property (nonatomic, assign) CGFloat whithValue;
@property (nonatomic, assign) CGFloat thinFaceValue;
@property (nonatomic, assign) CGFloat eyeValue;

@property (nonatomic, assign) CGFloat contrastValue;
@property (nonatomic, assign) CGFloat exposureValue;
@property (nonatomic, assign) CGFloat saturationValue;
@property (nonatomic, assign) CGFloat red;
@property (nonatomic, assign) CGFloat green;
@property (nonatomic, assign) CGFloat blue;
@property (nonatomic, assign) CGFloat hueValue;
@property (nonatomic, assign) CGFloat tint;
@property (nonatomic, assign) CGFloat temperature;
@property(nonatomic, assign) CGFloat brightValue;

@property(nonatomic, assign) CGFloat sharpenValue;
@property(nonatomic, assign) CGFloat ruddy;
@property(nonatomic, assign) CGFloat shadowValue;
@property(nonatomic, assign) CGFloat highlightsValue;
@property(nonatomic, assign) CGFloat vignetValue;

@property (nonatomic, assign) CGFloat adjustMouth;
@property (nonatomic, assign) CGFloat thinNose;
@property (nonatomic, assign) CGFloat thinChin;
@property (nonatomic, assign) CGFloat faceShave;
@property (nonatomic, assign) CGFloat eyesDistance;
@property (nonatomic, assign) CGFloat nosePosition;

@property (nonatomic, assign) NSInteger rotation;


@property (nonatomic, assign) CGFloat lipstickValue;
@property (nonatomic, assign) CGFloat blusherValue;
@property (nonatomic, assign) CGFloat lashValue;
@property (nonatomic, assign) CGFloat whitenTeethValue;
@property (nonatomic, assign) CGFloat eyeShadowValue;
@property (nonatomic, assign) CGFloat eyeLinesValue;
@property (nonatomic, assign) CGFloat browValue;
@property (nonatomic, assign) NSInteger lipstickType;
@property (nonatomic, assign) NSInteger blushType;
@property (nonatomic, assign) NSInteger lashType;
@property (nonatomic, assign) NSInteger eyeShadowType;
@property (nonatomic, assign) NSInteger eyeLinesType;
@property (nonatomic, assign) NSInteger browType;




- (instancetype)initWithDelegate:(id<RTCBeautyFilterDelegate>)delegate;
- (void)releaseInstance;

- (void)processVideoFrame:(CVPixelBufferRef)imageBuffer rotation:(NSInteger) rotation;

/// Process one video frame for beauty + face landmarks.
///
/// Output pixels keep the **input buffer orientation** (video is not rotated).
/// Face detect may temporarily rotate a BGRA copy when the face is sideways
/// (e.g. portrait .mov stored as 1920x1080); landmarks are mapped back into
/// the source coordinate space before filters run.
///
/// `rotation` (0/90/180/270) is optional host hint / display metadata
/// (`AVAssetTrack.preferredTransform`); it is stored on `self.rotation` for
/// the host and does not rotate the processed output.
///
/// `mediaTime` (seconds, typically PTS) drives time-based effects/stickers.
/// Pass a negative value to use the wall clock (live-preview default).
///
/// Supported input formats: 32BGRA, NV12 / 420f / 420v (biplanar).
- (void)processVideoFrame:(CVPixelBufferRef)imageBuffer
                 rotation:(NSInteger)rotation
                mediaTime:(double)mediaTime;

/// GLES 纹理输入（iOS 仅 `textureType=0` → `GL_TEXTURE_2D`）。
/// 须在宿主 **EAGL current** 线程调用；GPUPixel 会加入当前 `sharegroup` 以便采样该纹理。
///
/// `landmarks`：可选，归一化 `[0,1]` 交错 `x,y`（与纹理像素坐标系一致）；
/// `landmarkCount` 为 float 个数。传 `NULL`/`0` 时会读回纹理做检测（有 CPU/`glReadPixels` 开销）。
///
/// `rotation` / `mediaTime` 语义与 `-processVideoFrame:rotation:mediaTime:` 相同。
- (BOOL)processTexture:(unsigned int)textureId
                 width:(int)width
                height:(int)height
           textureType:(int)textureType
              rotation:(NSInteger)rotation
             mediaTime:(double)mediaTime
             landmarks:(nullable const float *)landmarks
         landmarkCount:(NSUInteger)landmarkCount;

/// 在 GPUPixel 自己的 EAGL Context 上从 BGRA 上传 `GL_TEXTURE_2D` 再处理。
/// `pixelBuffer` 须为 `kCVPixelFormatType_32BGRA`。
- (BOOL)processBGRAPixelBufferAsTexture:(CVPixelBufferRef)pixelBuffer
                               rotation:(NSInteger)rotation
                              mediaTime:(double)mediaTime
                              landmarks:(nullable const float *)landmarks
                          landmarkCount:(NSUInteger)landmarkCount
                                usedRot:(NSInteger)usedRot;

/// NV12 / 420f / 420v 双平面直入。Y、UV 绑成 GL 纹理后合成 RGBA，不再先转 BGRA。
/// `ycbcrParameters` 为 8 个 float：coefficients(4) + scaleBias(4)。可为 NULL，此时按 BT.601 video range。
- (BOOL)processNV12PixelBufferAsTexture:(CVPixelBufferRef)pixelBuffer
                        ycbcrParameters:(nullable const float *)ycbcrParameters
                               rotation:(NSInteger)rotation
                              mediaTime:(double)mediaTime
                              landmarks:(nullable const float *)landmarks
                          landmarkCount:(NSUInteger)landmarkCount
                                usedRot:(NSInteger)usedRot;

/// 下一帧渲染进这块 BGRA。尺寸不符则忽略，输出仍走 NV12。
- (void)setNextOutputBuffer:(nullable CVPixelBufferRef)pixelBuffer;

/// 为 YES 时，即使没有关键点也不再跑库内检测。
@property (nonatomic, assign) BOOL externalLandmarksAuthoritative;

/// 调用方给出的关键点可信度，0~1。当前只保存，供后续效果门控。
@property (nonatomic, assign) CGFloat landmarkTrust;

- (void)setSpecialEffectsSink:(NSInteger )index;
- (void)setLookupPath:(NSString *)path level:(CGFloat)level;
- (void)setStikerPath:(NSString *)path;

/// 开/关「双输出」：开启后除主输出外，额外产出本端镜像输出（didReceiveLocalPixelBuffer）。
/// 默认关闭；关闭时严格等价旧单路径行为（无第二次绘制/回读开销）。
/// 由上层在「前置 && 贴纸激活 && 本端镜像开」三条件同时满足时开启。
- (void)setStickerDualPresent:(BOOL)enabled;

/// 主贴纸「镜像补偿」：对主输出贴纸精灵的最终水平翻转结论取反（透传给主 stiker 的
/// SetInvertFlipTextureXEnabled）。用于「变换式镜像」宿主（LanvizeBeautyKit 编辑器）——
/// 引擎产出未镜像像素，输出侧（预览层 / EXIF / 导出容器 transform）对整帧做几何翻转，
/// 精灵需预翻转一次才能在翻转后保持文字可读。默认 NO。
/// 仅作用于贴纸精灵朝向，与美颜参数正交；实时音视频（QuickVO）不调用此入口，
/// 主输出/远端保持未镜像可读。宿主退出时须复位为 NO，避免共享引擎单例状态串台。
- (void)setStickerMirrorCompensation:(BOOL)on;

- (void)setStyleBeautyIndex:(NSInteger )index;
- (void)setStyleBeautyLevel:(CGFloat )Level;
- (void)setStyleBeautyIntensity:(CGFloat )Intensityl;

/// 在线复核。completion 回传具体 certificateStatus 码（1=通过 8=服务端判否
/// 2=解析失败 9=本地模式 -1=网络失败 0=未知），供上层按 definitive/transient 分流。
+ (void)checkString:(NSString *)key completion:(void (^)(NSInteger status))completion;

+ (BOOL)checkString:(NSString *)key name:(NSString *)name;

// ===== 两级鉴权查询（消费证书授权粒度）=====
// 入参为对应 proto 枚举的整型值 / 资源 id；整体未验签时一律返回 NO。
/// 整体本地验签是否通过。
+ (BOOL)isVerifySuccess;
/// 授权版本号：验签成功时自增，供上层做授权快照失效。
+ (NSUInteger)licenseEpoch;
/// 证书是否为在线验证模式（verifyMode == "online"）。仅本地验签通过后有效，
/// 否则返回 NO。上层据此决定 create 后是否需要立即联网复核。
+ (BOOL)isOnlineVerifyMode;
/// License.beautyUrl。未验签或证书未带该字段时返回空串。
+ (NSString *)beautyUrl;
/// tab 级：证书存在该 ModuleType 且启用。
+ (BOOL)isModuleEnabled:(NSInteger)moduleType;
/// item 级逐项判定。
+ (BOOL)isFaceTypeAuthorized:(NSInteger)faceType;
+ (BOOL)isStyleTypeAuthorized:(NSInteger)styleType;
+ (BOOL)isMakeupMainTypeAuthorized:(NSInteger)mainType;
+ (BOOL)isMakeupSubTypeAuthorized:(NSInteger)mainType subType:(NSInteger)subType;
+ (BOOL)isEffectsTypeAuthorized:(NSInteger)effectType;
+ (BOOL)isColorTypeAuthorized:(NSInteger)colorType;
+ (BOOL)isFilterAuthorized:(NSString *)filterId;
+ (BOOL)isStickerAuthorized:(NSString *)stickerId;
+ (BOOL)isVirtualBlurAuthorized;
+ (BOOL)isVirtualCustomAuthorized;
/// 运行时开关鉴权调试日志（默认关）。开启后 Is*Authorized 查询以【AUTH】前缀
/// 打印返回值，并在开启当下 dump 一次证书授权结构（【AUTH-PB】）。
+ (void)setAuthDebugLog:(BOOL)enabled;

/// 注册授权状态变更回调（C++ 真值源 isVerifySuccess_ 每次变化时触发）。
/// verified=YES 已授权，NO 已撤销。回调可能来自非主线程，上层需自行派发到主线程。
/// 传 nil 注销。
+ (void)setAuthStatusChangedHandler:(void (^)(BOOL verified))handler;

// Room Effect Parameters
- (void)setFlipXFlipFlag:(BOOL)flag;
- (void)setFlipXFlipYFlag:(BOOL)flag;
- (void)setToonThreshold:(CGFloat)threshold;
- (void)setSmoothToonThreshold:(CGFloat)threshold;
- (void)setSmoothToonBlurRadius:(CGFloat)blurRadius;

// MARK: - Raw Pixel Buffer Access (Read-Only)
/// Returns the current RGBA frame buffer, if available.
/// @note The caller does NOT own the returned pointer; it is owned by `SinkRawData` and is only
///       valid until the next call to -processVideoFrame:rotation:.
/// @note On iOS, `rgba_buffer_` is currently not populated by the render path and will
///       contain all-zero contents. Use I420 or CVPixelBuffer delegate paths for real data.
///       This is a known limitation; the data will remain empty until the C++ render path
///       is fixed in a follow-up change.
- (const uint8_t * _Nullable)rgbaBuffer NS_SWIFT_NAME(rgbaBuffer());

/// Returns the current I420 frame buffer, if available.
/// @note The caller does NOT own the returned pointer; it is owned by `SinkRawData` and is only
///       valid until the next call to -processVideoFrame:rotation:.
- (const uint8_t * _Nullable)i420Buffer NS_SWIFT_NAME(i420Buffer());

/// Width of the last processed frame, or 0 if no frame has been processed yet.
- (NSInteger)frameWidth;

/// Height of the last processed frame, or 0 if no frame has been processed yet.
- (NSInteger)frameHeight;

@end

/// 一次人脸关键点检测的结果。`landmarks` 在对象存活期间有效。
__attribute__((visibility("default")))
@interface RTCFaceLandmarkResult : NSObject
@property (nonatomic, readonly, nullable) const float *landmarks;
@property (nonatomic, readonly) NSUInteger count;
@property (nonatomic, readonly) NSInteger usedRotation;
@property (nonatomic, readonly, getter=isEmpty) BOOL empty;
@end

/// 独立的人脸关键点检测。与滤镜链内的检测器不是同一个实例。
__attribute__((visibility("default")))
@interface RTCFaceLandmarkDetector : NSObject
/// 调用方保留的检测长边上限。此处不再按它预缩小，长边缩到数百像素会让关键点向内收缩。
/// 真正的缩放在 FaceDetector 内，且只在长边超过 1280 时发生。
@property (nonatomic, assign) NSInteger maxDetectLongSide;
- (nonnull RTCFaceLandmarkResult *)detectInPixelBuffer:(CVPixelBufferRef)pixelBuffer
                                  hintRotation:(NSInteger)hintRotation
    NS_SWIFT_NAME(detect(in:hintRotation:));
- (void)reset;
@end
