local active_border_color = { colors = { "rgba(7daea3ff)", "rgba(d8a657ff)" }, angle = 45 }
local inactive_border_color = "rgba(3c3836cc)"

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

-- A little reflected light from the lake around the focused window
hl.config({
  decoration = {
    shadow = {
      enabled = true,
      range = 20,
      render_power = 2,
      offset = { 0, 0 },
      color = "rgba(7daea333)",
      color_inactive = "rgba(00000000)",
    },
  },
})
