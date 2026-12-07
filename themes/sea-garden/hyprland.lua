local active_border_color = { colors = { "rgba(f2a03aff)", "rgba(7ec4c0ff)" }, angle = 45 }
local inactive_border_color = "rgba(171d20cc)"

hl.config({
  general = {
    col = {
      active_border = active_border_color,
      inactive_border = inactive_border_color,
    },
  },

  group = {
    col = {
      border_active = active_border_color,
      border_inactive = inactive_border_color,
    },
  },
})

-- A faint orange glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(f2a03a33)",
      color_inactive = "rgba(00000000)",
    },
  },
})
