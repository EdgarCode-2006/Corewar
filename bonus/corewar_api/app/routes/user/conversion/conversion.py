from fastapi import APIRouter
from fastapi.responses import JSONResponse
from fastapi import FastAPI, File, UploadFile, HTTPException, BackgroundTasks
from typing import List
import shutil
import subprocess
from app.utils import cor_to_asm
import os
import re
from fastapi.responses import FileResponse

router = APIRouter()

def remove_ansi_codes(text: str) -> str:
    ansi_escape = re.compile(r'\x1b\[[0-9;]*m')
    return ansi_escape.sub('', text)

def cleanup_file(path: str):
    os.remove(path)

@router.post("/cor_to_s")
async def to_asm(file: UploadFile = File(...),  background_tasks: BackgroundTasks = BackgroundTasks()):
    response = {}
    temp_filename = file.filename
    if  not file.filename.endswith(".cor"):
        raise HTTPException(status_code=400, detail=f"Invalid file extension .cor only. {file.filename}")
    try:
        with open(temp_filename, "wb") as f:
            shutil.copyfileobj(file.file, f)
        asm_filename = cor_to_asm.cor_to_asm(temp_filename)
        if asm_filename is None:
            if os.path.exists(temp_filename):
                os.remove(temp_filename)
            raise HTTPException(status_code=400, detail=f"Invalid syntax in {file.filename}")
        response = FileResponse(
            asm_filename,
            media_type='text/plain',
            headers={"Content-Disposition": f"attachment; filename={os.path.basename(asm_filename)}"}
        )
        background_tasks.add_task(cleanup_file, asm_filename)
        return response
    finally:
        if os.path.exists(temp_filename):
            os.remove(temp_filename)


@router.post("/s_to_cor")
async def to_cor(file: UploadFile = File(...), background_tasks: BackgroundTasks = BackgroundTasks()):
    response = []
    if  not file.filename.endswith(".s"):
        raise HTTPException(status_code=400, detail=f"Invalid file extension .cor only. {file.filename}")
    temp_filename = file.filename
    try:
        with open(temp_filename, "wb") as f:
            shutil.copyfileobj(file.file, f)
        print(temp_filename)
        output_filename = temp_filename.replace(".s", ".cor")
        process = subprocess.Popen(
            ['./app/utils/asm', temp_filename],
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE
        )
        stdout, stderr = process.communicate()
        stderr = remove_ansi_codes(stderr.decode())
        if process.returncode != 0:
            if os.path.exists(temp_filename):
                os.remove(temp_filename)
            raise HTTPException(status_code=500, detail=f"Error during binary execution: {stderr}")

        response = FileResponse(
            output_filename,
            media_type='application/octet-stream',
            headers={"Content-Disposition": f"attachment; filename={os.path.basename(output_filename)}"}
        )
        background_tasks.add_task(cleanup_file, output_filename)
        return response

    finally:
        if os.path.exists(temp_filename):
            os.remove(temp_filename)
