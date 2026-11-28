"""Developer-only: derive MSIX visual assets from the unchanged official ICO."""
from pathlib import Path
from PIL import Image
root=Path(__file__).resolve().parent.parent
image=Image.open(root/'assets/icons/pet.ico').convert('RGBA')
target=root/'store/Assets';target.mkdir(exist_ok=True,parents=True)
for name,base in [('StoreLogo',50),('Square44x44Logo',44),('Square150x150Logo',150)]:
    for scale in [100,200,400]:
        size=base*scale//100
        # Same square canvas, alpha, composition and aspect ratio; no crop/repaint.
        image.resize((size,size),Image.Resampling.LANCZOS).save(target/(name+('' if scale==100 else f'.scale-{scale}')+'.png'),optimize=True)
