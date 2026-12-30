import UIKit
import Metal
import MetalKit
import AVFoundation
import GameController
import UniformTypeIdentifiers`nimport simd

final class ViewController: UIViewController, MTKViewDelegate, UIDocumentPickerDelegate {
    private var mtkView: MTKView!
    private var device: MTLDevice!
    private var commandQueue: MTLCommandQueue!
    private var pipeline: MTLRenderPipelineState!
    private var texture: MTLTexture?
    private var sampler: MTLSamplerState!
    private var viewportSize: SIMD2<UInt32> = SIMD2(1, 1)

    private var audioEngine = AVAudioEngine()
    private var audioNode: AVAudioSourceNode?
    private let audioFormat = AVAudioFormat(standardFormatWithSampleRate: 44100, channels: 2)!

    private var displayLink: CADisplayLink?
    private var biosURL: URL?
    private var isoURL: URL?
    private var pendingPickKind: PickKind = .bios
    private var buttons: UInt32 = 0

    private let statusLabel = UILabel()
    private let biosButton = UIButton(type: .system)
    private let isoButton = UIButton(type: .system)
    private let bootButton = UIButton(type: .system)

    enum PickKind { case bios, iso }

    override func viewDidLoad() {
        super.viewDidLoad()
        view.backgroundColor = .black
        setupMetal()
        setupUI()
        setupAudio()
        setupControllers()

        let docs = FileManager.default.urls(for: .documentDirectory, in: .userDomainMask).first?.path ?? ""
        _ = docs.withCString { cDocs in
            pcsx2_ios_init(cDocs, cDocs)
        }
        status("Init OK. Pick BIOS folder/file and an ISO, then Boot.")

        displayLink = CADisplayLink(target: self, selector: #selector(stepFrame))
        displayLink?.add(to: .main, forMode: .common)
    }

    deinit {
        pcsx2_ios_shutdown()
        audioEngine.stop()
    }

    private func setupMetal() {
        guard let device = MTLCreateSystemDefaultDevice() else {
            fatalError("Metal not supported")
        }
        self.device = device
        mtkView = MTKView(frame: view.bounds, device: device)
        mtkView.autoresizingMask = [.flexibleWidth, .flexibleHeight]
        mtkView.colorPixelFormat = .bgra8Unorm
        mtkView.framebufferOnly = true
        mtkView.delegate = self
        mtkView.isPaused = true
        mtkView.enableSetNeedsDisplay = false
        view.addSubview(mtkView)
        commandQueue = device.makeCommandQueue()

        let src = """
        #include <metal_stdlib>
        using namespace metal;
        struct VOut { float4 pos [[position]]; float2 uv; };
        vertex VOut vtx(uint vid [[vertex_id]]) {
            float2 pos[4] = { {-1,-1},{1,-1},{-1,1},{1,1} };
            float2 uv[4]  = { {0,1},{1,1},{0,0},{1,0} };
            VOut o; o.pos=float4(pos[vid],0,1); o.uv=uv[vid]; return o;
        }
        fragment float4 frag(VOut in [[stage_in]], texture2d<float> tex [[texture(0)]], sampler s [[sampler(0)]]) {
            return tex.sample(s, in.uv);
        }
        """
        let lib = try! device.makeLibrary(source: src, options: nil)
        let desc = MTLRenderPipelineDescriptor()
        desc.vertexFunction = lib.makeFunction(name: "vtx")
        desc.fragmentFunction = lib.makeFunction(name: "frag")
        desc.colorAttachments[0].pixelFormat = mtkView.colorPixelFormat
        pipeline = try! device.makeRenderPipelineState(descriptor: desc)

        let sdesc = MTLSamplerDescriptor()
        sdesc.minFilter = .linear
        sdesc.magFilter = .linear
        sampler = device.makeSamplerState(descriptor: sdesc)
    }

    private func setupUI() {
        statusLabel.textColor = .white
        statusLabel.font = .monospacedSystemFont(ofSize: 12, weight: .regular)
        statusLabel.numberOfLines = 3
        statusLabel.translatesAutoresizingMaskIntoConstraints = false

        func style(_ b: UIButton, _ title: String, _ sel: Selector) {
            b.setTitle(title, for: .normal)
            b.setTitleColor(.white, for: .normal)
            b.backgroundColor = UIColor(white: 0.2, alpha: 0.8)
            b.layer.cornerRadius = 8
            b.contentEdgeInsets = UIEdgeInsets(top: 8, left: 10, bottom: 8, right: 10)
            b.addTarget(self, action: sel, for: .touchUpInside)
            b.translatesAutoresizingMaskIntoConstraints = false
        }
        style(biosButton, "Pick BIOS", #selector(pickBios))
        style(isoButton, "Pick ISO", #selector(pickIso))
        style(bootButton, "Boot", #selector(boot))

        let row = UIStackView(arrangedSubviews: [biosButton, isoButton, bootButton])
        row.axis = .horizontal
        row.spacing = 8
        row.translatesAutoresizingMaskIntoConstraints = false

        view.addSubview(statusLabel)
        view.addSubview(row)
        NSLayoutConstraint.activate([
            statusLabel.leadingAnchor.constraint(equalTo: view.safeAreaLayoutGuide.leadingAnchor, constant: 12),
            statusLabel.trailingAnchor.constraint(equalTo: view.safeAreaLayoutGuide.trailingAnchor, constant: -12),
            statusLabel.topAnchor.constraint(equalTo: view.safeAreaLayoutGuide.topAnchor, constant: 8),
            row.leadingAnchor.constraint(equalTo: view.safeAreaLayoutGuide.leadingAnchor, constant: 12),
            row.topAnchor.constraint(equalTo: statusLabel.bottomAnchor, constant: 8)
        ])

        // Minimal touch controls
        let controls: [(String, UInt32)] = [("◀", 0x0001), ("▶", 0x0002), ("▲", 0x0004), ("▼", 0x0008), ("X", 0x4000), ("O", 0x2000), ("□", 0x8000), ("△", 0x1000)]
        let controlRow = UIStackView()
        controlRow.axis = .horizontal
        controlRow.spacing = 6
        controlRow.translatesAutoresizingMaskIntoConstraints = false
        for (title, mask) in controls {
            let b = UIButton(type: .system)
            b.setTitle(title, for: .normal)
            b.setTitleColor(.white, for: .normal)
            b.backgroundColor = UIColor(white: 0.25, alpha: 0.7)
            b.layer.cornerRadius = 6
            b.tag = Int(mask)
            b.addTarget(self, action: #selector(touchDown(_:)), for: .touchDown)
            b.addTarget(self, action: #selector(touchUp(_:)), for: [.touchUpInside, .touchUpOutside, .touchCancel])
            b.widthAnchor.constraint(equalToConstant: 44).isActive = true
            b.heightAnchor.constraint(equalToConstant: 40).isActive = true
            controlRow.addArrangedSubview(b)
        }
        view.addSubview(controlRow)
        NSLayoutConstraint.activate([
            controlRow.leadingAnchor.constraint(equalTo: view.safeAreaLayoutGuide.leadingAnchor, constant: 12),
            controlRow.bottomAnchor.constraint(equalTo: view.safeAreaLayoutGuide.bottomAnchor, constant: -12)
        ])
    }

    @objc private func touchDown(_ sender: UIButton) { buttons |= UInt32(sender.tag) }
    @objc private func touchUp(_ sender: UIButton) { buttons &= ~UInt32(sender.tag) }

    private func setupAudio() {
        let engine = audioEngine
        let format = audioFormat
        let node = AVAudioSourceNode { _, _, frameCount, audioBufferList -> OSStatus in
            let abl = UnsafeMutableAudioBufferListPointer(audioBufferList)
            let n = Int(frameCount)
            let left = abl[0].mData!.assumingMemoryBound(to: Float.self)
            let right = abl.count > 1 ? abl[1].mData!.assumingMemoryBound(to: Float.self) : left
            var tmp = [Int16](repeating: 0, count: n * 2)
            _ = pcsx2_ios_read_audio(&tmp, n)
            for i in 0..<n {
                left[i] = Float(tmp[i*2]) / 32768.0
                right[i] = Float(tmp[i*2+1]) / 32768.0
            }
            return noErr
        }
        audioNode = node
        engine.attach(node)
        engine.connect(node, to: engine.mainMixerNode, format: format)
        do {
            try engine.start()
        } catch {
            status("Audio start failed: \(error.localizedDescription)")
        }
    }

    private func setupControllers() {
        NotificationCenter.default.addObserver(forName: .GCControllerDidConnect, object: nil, queue: .main) { [weak self] _ in
            self?.status("Controller connected")
        }
        GCController.startWirelessControllerDiscovery(completionHandler: nil)
    }

    private func pollController() {
        guard let pad = GCController.controllers().first?.extendedGamepad else { return }
        var b: UInt32 = 0
        if pad.dpad.left.isPressed { b |= 0x0001 }
        if pad.dpad.right.isPressed { b |= 0x0002 }
        if pad.dpad.up.isPressed { b |= 0x0004 }
        if pad.dpad.down.isPressed { b |= 0x0008 }
        if pad.buttonA.isPressed { b |= 0x2000 } // Cross
        if pad.buttonB.isPressed { b |= 0x4000 } // Circle
        if pad.buttonX.isPressed { b |= 0x8000 } // Square
        if pad.buttonY.isPressed { b |= 0x1000 } // Triangle
        if pad.leftShoulder.isPressed { b |= 0x0400 }
        if pad.rightShoulder.isPressed { b |= 0x0800 }
        buttons |= b
        pcsx2_ios_set_buttons(buttons, pad.leftThumbstick.xAxis.value, pad.leftThumbstick.yAxis.value, pad.rightThumbstick.xAxis.value, pad.rightThumbstick.yAxis.value)
    }

    @objc private func pickBios() { presentPicker(kind: .bios) }
    @objc private func pickIso() { presentPicker(kind: .iso) }

    private func presentPicker(kind: PickKind) {
        pendingPickKind = kind
        let types: [UTType]
        switch kind {
        case .bios:
            types = [.folder, .data, .item]
        case .iso:
            var t: [UTType] = [.data, .item]
            if let iso = UTType(filenameExtension: "iso") { t.insert(iso, at: 0) }
            if let chd = UTType(filenameExtension: "chd") { t.insert(chd, at: 1) }
            types = t
        }
        let picker = UIDocumentPickerViewController(forOpeningContentTypes: types, asCopy: false)
        picker.delegate = self
        picker.allowsMultipleSelection = false
        present(picker, animated: true)
    }

    func documentPicker(_ controller: UIDocumentPickerViewController, didPickDocumentsAt urls: [URL]) {
        guard let url = urls.first else { return }
        let scoped = url.startAccessingSecurityScopedResource()
        defer { if scoped { url.stopAccessingSecurityScopedResource() } }
        // Copy into Documents for persistent access.
        let docs = FileManager.default.urls(for: .documentDirectory, in: .userDomainMask).first!
        let dst = docs.appendingPathComponent(url.lastPathComponent)
        try? FileManager.default.removeItem(at: dst)
        do {
            if url.hasDirectoryPath {
                if FileManager.default.fileExists(atPath: dst.path) == false {
                    try FileManager.default.copyItem(at: url, to: dst)
                }
                biosURL = dst
                status("BIOS dir selected: \(dst.lastPathComponent)")
            } else {
                try FileManager.default.copyItem(at: url, to: dst)
                if pendingPickKind == .bios {
                    biosURL = dst.deletingLastPathComponent()
                    status("BIOS selected: \(dst.lastPathComponent)")
                } else {
                    isoURL = dst
                    status("ISO selected: \(dst.lastPathComponent)")
                }
            }
        } catch {
            status("Copy failed: \(error.localizedDescription)")
        }
    }

    @objc private func boot() {
        let docs = FileManager.default.urls(for: .documentDirectory, in: .userDomainMask).first!
        let biosDir = (biosURL ?? docs).path
        let settingsDir = docs.appendingPathComponent("settings", isDirectory: true).path
        try? FileManager.default.createDirectory(atPath: settingsDir, withIntermediateDirectories: true)

        let initRc = biosDir.withCString { b in settingsDir.withCString { s in pcsx2_ios_init(b, s) } }
        guard initRc == 0 else { status("Init failed: \(initRc)"); return }
        guard let iso = isoURL else { status("Pick an ISO/CHD first"); return }
        let bootRc = iso.path.withCString { pcsx2_ios_boot_iso($0) }
        status("boot rc=\(bootRc) iso=\(iso.lastPathComponent)")
    }

    @objc private func stepFrame() {
        pollController()
        _ = pcsx2_ios_run_frame()
        mtkView.draw()
        buttons = 0 // touch buttons latch per frame; controller bits OR'ed in poll
    }

    private func status(_ s: String) {
        print("[PCSX2iOS] \(s)")
        statusLabel.text = s
    }

    func mtkView(_ view: MTKView, drawableSizeWillChange size: CGSize) {
        viewportSize = SIMD2(UInt32(size.width), UInt32(size.height))
    }

    func draw(in view: MTKView) {
        guard let drawable = view.currentDrawable,
              let desc = view.currentRenderPassDescriptor,
              let cmd = commandQueue.makeCommandBuffer(),
              let enc = cmd.makeRenderCommandEncoder(descriptor: desc) else { return }

        var fb = pcsx2_ios_framebuffer(data: nil, width: 0, height: 0, pitch: 0)
        if pcsx2_ios_get_framebuffer(&fb) == 0, let data = fb.data, fb.width > 0, fb.height > 0 {
            let w = Int(fb.width)
            let h = Int(fb.height)
            let tdesc = MTLTextureDescriptor.texture2DDescriptor(pixelFormat: .rgba8Unorm, width: w, height: h, mipmapped: false)
            tdesc.usage = [.shaderRead]
            if texture == nil || texture?.width != w || texture?.height != h {
                texture = device.makeTexture(descriptor: tdesc)
            }
            if let tex = texture {
                tex.replace(region: MTLRegionMake2D(0, 0, w, h), mipmapLevel: 0, withBytes: data, bytesPerRow: Int(fb.pitch))
                enc.setRenderPipelineState(pipeline)
                enc.setFragmentTexture(tex, index: 0)
                enc.setFragmentSamplerState(sampler, index: 0)
                enc.drawPrimitives(type: .triangleStrip, vertexStart: 0, vertexCount: 4)
            }
        }
        enc.endEncoding()
        cmd.present(drawable)
        cmd.commit()
    }
}
