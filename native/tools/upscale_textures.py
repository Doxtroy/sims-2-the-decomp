#!/usr/bin/env python3
"""Paquete de texturas en alta resolucion pour le port 3DS, a partir de --dumptex.

    python native/tools/upscale_textures.py <dossier dump> <dossier textures> --esrgan <realesrgan-ncnn-vulkan.exe>
    python native/tools/upscale_textures.py <dossier dump> <dossier textures> --pth <modele.pth> [--scale 2]

--pth : n'importe quel modele d'openmodeldb.org (ESRGAN, SPAN, Compact...) par PyTorch + spandrel (GPU CUDA si
presente). --scale 2 : la sortie du modele ramenee a x2 (moins de details inventes).

Chaque BMP du dump (XXXXXXXX.bmp, 32 bits, 4e octet = alpha) est agrandi par Real-ESRGAN (x4, plafonne a 1024) : la
couleur par le reseau, apres avoir etendu les couleurs opaques sous les texels transparents (sinon un halo sombre),
l'alpha par Lanczos puis rendu net s'il n'avait que 0 et 255. Les textures deja faites sont sautees. Le resultat sort
de la ROM de l'utilisateur : il reste sur sa carte SD.
"""
import argparse, struct, subprocess, sys, tempfile
from pathlib import Path
from PIL import Image, ImageFilter


def read_bmp32(path):
    data = path.read_bytes()
    off, = struct.unpack_from("<I", data, 10)
    w, h = struct.unpack_from("<ii", data, 18)
    bpp, = struct.unpack_from("<H", data, 28)
    if bpp == 32:
        img = Image.frombuffer("RGBA", (w, abs(h)), data[off:off + w * abs(h) * 4], "raw", "BGRA", 0, -1 if h > 0 else 1)
        return img.copy()
    return Image.open(path).convert("RGBA")


def write_bmp32(path, img):
    w, h = img.size
    raw = img.transpose(Image.FLIP_TOP_BOTTOM).tobytes("raw", "BGRA")
    head = b"BM" + struct.pack("<IHHI", 54 + len(raw), 0, 0, 54)
    info = struct.pack("<IiiHHIIiiII", 40, w, h, 1, 32, 0, len(raw), 2835, 2835, 0, 0)
    path.write_bytes(head + info + raw)


def bleed(img):
    """couleurs opaques etendues sous les texels transparents"""
    rgb = img.convert("RGB")
    a = img.getchannel("A")
    if a.getextrema()[0] == 255:
        return rgb
    mask = a.point(lambda v: 255 if v > 0 else 0)
    out = rgb.copy()
    for _ in range(8):
        grown = out.filter(ImageFilter.BoxBlur(1))
        out = Image.composite(out, grown, mask)
        mask = mask.filter(ImageFilter.MaxFilter(3))
    return out


def run_pth(model_path, src, dst):
    import numpy as np
    import torch
    from spandrel import ModelLoader
    dev = "cuda" if torch.cuda.is_available() else "cpu"
    model = ModelLoader().load_from_file(model_path).to(dev).eval()
    for p in sorted(src.glob("*.png")):
        img = np.asarray(Image.open(p).convert("RGB"), dtype=np.float32) / 255.0
        x = torch.from_numpy(img).permute(2, 0, 1).unsqueeze(0).to(dev)
        with torch.no_grad():
            y = model(x).clamp(0, 1)[0].permute(1, 2, 0).cpu().numpy()
        Image.fromarray((y * 255.0 + 0.5).astype("uint8")).save(dst / p.name)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dump")
    ap.add_argument("out")
    ap.add_argument("--esrgan")
    ap.add_argument("--pth")
    ap.add_argument("--scale", type=int, default=4, choices=(1, 2, 4))
    ap.add_argument("--model", default="realesrgan-x4plus")
    ap.add_argument("--max", type=int, default=1024)
    ap.add_argument("--min-size", type=int, default=64,
                    help="les textures plus petites (largeur ou hauteur) restent d'origine : le modele y invente trop")
    ap.add_argument("--skip", default="", help="empreintes a laisser d'origine, separees par des virgules")
    args = ap.parse_args()
    dump, out = Path(args.dump), Path(args.out)
    out.mkdir(parents=True, exist_ok=True)
    skip = {h.strip().lower() for h in args.skip.split(",") if h.strip()}
    todo = []
    for p in sorted(dump.glob("*.bmp")):
        if (out / p.name).exists() or p.stem.lower() in skip:
            continue
        w, h = struct.unpack_from("<ii", p.read_bytes()[:26], 18)
        if min(w, abs(h)) < args.min_size:
            continue
        todo.append(p)
    if not todo:
        print("rien a faire")
        return
    with tempfile.TemporaryDirectory() as tmp:
        src, dst = Path(tmp, "in"), Path(tmp, "out")
        src.mkdir(); dst.mkdir()
        tex = {}
        for p in todo:
            img = read_bmp32(p)
            tex[p.stem] = img
            bleed(img).save(src / (p.stem + ".png"))
        if args.pth:
            run_pth(args.pth, src, dst)
        elif args.esrgan:
            exe = Path(args.esrgan)
            r = subprocess.run([str(exe), "-i", str(src), "-o", str(dst), "-n", args.model, "-s", "4", "-f", "png"],
                               cwd=exe.parent, capture_output=True, text=True)
            if r.returncode:
                sys.exit("Real-ESRGAN : " + r.stderr[-2000:])
        else:
            sys.exit("--esrgan ou --pth")
        for stem, img in tex.items():
            w, h = img.size
            f = args.scale
            while (w * f > args.max or h * f > args.max) and f > 1:
                f //= 2
            big = Image.open(dst / (stem + ".png")).convert("RGB")
            if big.size != (w * f, h * f):
                big = big.resize((w * f, h * f), Image.LANCZOS)
            a = img.getchannel("A")
            lo, hi = a.getextrema()
            if lo == 255:
                alpha = Image.new("L", big.size, 255)
            else:
                alpha = a.resize(big.size, Image.LANCZOS)
                if set(a.getdata()) <= {0, 255}:
                    alpha = alpha.point(lambda v: 255 if v >= 128 else 0)
            big.putalpha(alpha)
            write_bmp32(out / (stem + ".bmp"), big)
            print(stem, "%dx%d -> %dx%d" % (w, h, w * f, h * f))


if __name__ == "__main__":
    main()
