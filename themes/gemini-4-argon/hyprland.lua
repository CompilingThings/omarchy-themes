local active_border_color = { colors = { "rgba(4285f4ff)", "rgba(ea4335ff)", "rgba(fbbc05ff)", "rgba(34a853ff)" }, angle = 45 }
local inactive_border_color = "rgba(1a1a1acc)"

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

-- A faint blue glow around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(4285f433)",
      color_inactive = "rgba(00000000)",
    },
  },
})
