EMPTY = -1


def simulate(pages, frame_count, on_step):
    frames = [EMPTY] * frame_count
    next_index = hits = faults = 0
    for step, page in enumerate(pages):
        is_hit = page in frames
        if is_hit:
            hits += 1
        else:
            faults += 1
            frames[next_index] = page
            next_index = (next_index + 1) % frame_count
        on_step(step, page, frames, is_hit)
    return {"frames": frames, "hits": hits, "faults": faults}
